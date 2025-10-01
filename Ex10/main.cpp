#include <iostream>
#include <fstream>
#include <iomanip>
#include <mpi.h>
#include "CommessoViaggiatore.h"

using namespace std;

int main(int argc, char* argv[]) {
    
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int M, n, K, N_migr;
    double P_cross, P_X, P_R, P_S, p_sort;

    ifstream fin("input_regulation.txt");
    if(fin.is_open()) {
        fin >> M >> n >> K >> N_migr >> p_sort >> P_cross >> P_X >> P_R >> P_S;
    } else {
        if(rank == 0)
            cerr << "Impossibile aprire file input_regulation.txt" << endl;
        MPI_Finalize();
        return -1;
    }

    ifstream input("seed.in");
    int seed[4];
    string property;
    if (input.is_open()){
        while ( !input.eof() ){
            input >> property;
            if( property == "RANDOMSEED" ){
                input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

    //Setto seed diversi per ogni rank
    for(int i=0; i<4; i++) {
        seed[i]+= (i+1) * rank;
    }

    //Ogni rank crea la sua popolazione indipendente
    Popolazione pop;
    pop.Set_p_sort(p_sort);
    pop.inizialize(seed);
    int n_city = pop.Get_n_city();

    if(rank == 0) {
        cout << "Inizializzazione completata!" << endl;
    }

    //File separato per ogni continente
    ofstream f_L("L_mean/L_mean_rank" + to_string(rank) + ".dat");
    f_L << "#Gen    <L>     L_best" << endl;

    for(int i=0; i<M; i++) {
        pop.sorting();

        //SCAMBIO MIGLIORI OGNI K GENERAZIONI
        if ((i+1) % K == 0 && N_migr > 0) {
   
            int len_tot = N_migr * n_city;          

            //Costruisco la matrice con i migliori N_migr
            Mat<int> migr_send(N_migr, n_city);
            for (int k=0; k<N_migr; k++) {
                migr_send.row(k) = pop.Get_emigrant(k);
            }

            //Preparo matrice per ricevere
            Mat<int> migr_recv(N_migr, n_city);

            //Destinazione e sorgente (migrazione "a catena")
            int dest   = (rank + 1) % size;
            int source = (rank - 1 + size) % size;

            //Invio e ricezione in un'unica chiamata
            MPI_Sendrecv(migr_send.memptr(), len_tot, MPI_INT, dest, 0,
                        migr_recv.memptr(), len_tot, MPI_INT, source, 0,
                        MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            //Inserisco i migranti ricevuti al posto dei peggiori
            for (int k=0; k<N_migr; k++) {
                pop.Set_immigrant(migr_recv.row(k), k);
            }

            //Ordino la popolazione aggiornata
            pop.sorting();
        }

        f_L << setw(6) << i+1 << "\t"
            << setw(8) << pop.Get_Lmean(n) << "\t"
            << pop.Get_Lmean(1) << endl;

        pop.crossover(P_cross);
        pop.mutations(P_X, P_R, P_S);
        pop.evaluate();
    }

    //Raccolta del miglior percorso tra tutti i continenti
    pop.sorting();
    Row<int> best_local = pop.Get_emigrant(0); 

    Row<int> all_data;  
    if (rank == 0) {
        all_data.set_size(size * n_city);  //Dove raccolgo tutti i percorsi
    }

    //Gather: ogni processo invia il proprio best_local a rank 0
    MPI_Gather(best_local.memptr(), n_city, MPI_INT,
            all_data.memptr(), n_city, MPI_INT,
            0, MPI_COMM_WORLD);

    // Solo il rank 0 riceve e inserisce
    if (rank == 0) {
        for (int r = 0; r < size; r++) {
            Row<int> received = all_data.subvec(r * n_city, (r + 1) * n_city - 1);
            pop.Set_immigrant(received, r);  // inserisce nei percorsi peggiori
        }
        double L_best = pop.finalize();
        cout << "Distanza minima trovata = " << L_best << endl;
    }

    MPI_Finalize();
    return 0;
}