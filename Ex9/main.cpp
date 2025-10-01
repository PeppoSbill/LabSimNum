#include <iostream>
#include <fstream>
#include <iomanip>
#include "CommessoViaggiatore.h"

using namespace std;

int main() {

    int M; //Numero di generazioni
    int n; //Numero di primi elementi su cui mediare L
    string file_name; //File con L medio e L best

    //Parametri probabilistici di regolazione:

    double P_cross; //Probabilità Crossover
    double P_X;  //Probabilità mutazione scambio
    double P_R;  //Probabilità mutazione inversione
    double P_S;  //Probabilità mutazione spostamento
    double p_sort; //Regola la selezione

    ifstream fin("INPUT/input_regulation.txt");
    if(fin.is_open()) {
        fin >> M >> n >> file_name >> p_sort >> P_cross >> P_X >> P_R >> P_S;
    } else {
        cerr << "Impossibile aprire file input_regulation.txt" << endl;
        return -1;
    }

    Popolazione pop;

    pop.Set_p_sort(p_sort);

    ofstream f_L(file_name);
    f_L << "#Gen    <L>     L_best" << endl;

    pop.inizialize();

    for(int i=0; i<M; i++) {
        
        pop.sorting();

        f_L << setw(6) << i+1 << "\t" << setw(8) << pop.Get_Lmean(n) << "\t" << pop.Get_Lmean(1) << endl;

        pop.crossover(P_cross);
        pop.mutations(P_X, P_R, P_S);

        pop.evaluate();
    }

    double L_best = pop.finalize();
    cout << "Distanza minima trovata: " << L_best << endl;
    cout << "L_medio per ogni generazione in " << file_name << endl;

    return 0;
}
