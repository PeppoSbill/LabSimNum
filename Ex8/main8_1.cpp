#include "funzioni.h"
#include <iomanip>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {

    if(argc!=5) {
        cerr << "Utilizzo programma: " << argv[0] << " <x_0> <delta> <mu> <sigma>" << endl;
        return -1;
    }

    double x = stod(argv[1]);
    double delta = stod(argv[2]);
    double mu = stod(argv[3]);
    double sigma = stod(argv[4]);

    Psi psi(x, mu, sigma);
    Random ran;

    int seed[4];
    int p1, p2;
    ifstream Primes("../PRNG/primes64001.in");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
    } else cerr << "PROBLEM: Unable to open Primes" << endl;
    Primes.close();

    ifstream input("../PRNG/seed.in");
    string property;
    if(input.is_open()){
        while ( !input.eof() ){
            input >> property;
            if( property == "RANDOMSEED" ){
                input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
                ran.SetRandom(seed,p1,p2);
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

    int M = 10000000; //Numero steps totali
    int N = 100;     //Numero blocchi
    int L=M/N;

    double H = 0;
    double H2 = 0;
    double H_sum, H_av;
    int accettazioni = 0;

    ofstream fout("Risultati/H_mean.dat");
    fout << "#Block <H>          sigma_H" << endl;

    //Per istogramma di psi2
    int nbins = 1000;
    double x_cut = 3.0;
    double bin_L = 2.0 * x_cut / nbins;
    vector<double> psi2_camp(nbins, 0.0);

    //termalizzazione
    for(int i = 0; i < 50000; i++) psi.Metropolis(ran, delta);

    for(int i=1; i<=N; i++) {
        H_sum = 0;
        H_av = 0;
        for(int j=0; j<L; j++) {
            if(psi.Metropolis(ran,delta)) {
                accettazioni++;
            }
            H_sum += psi.Hamiltonian();
            //Per istogramma di psi2 (nel ciclo for degli steps del metropolis)
            x = psi.Get_x();
            if (fabs(x) < x_cut) {
                int index = static_cast<int>((x + x_cut) / bin_L);
                if (index >= 0 && index < nbins) {
                    psi2_camp[index]++;
                }
            }
        }
        H_av=H_sum/L;
        H += H_av;
        H2 += H_av*H_av;
        fout << i << "\t   " << fixed << setprecision(6) << H/i << "\t" << error(H/i, H2/i, i-1) << endl;
    }

    cout << "Rate accettazioni x: " << double(accettazioni)/M << endl;
    cout << "Valore per blocco nel file H_mean.dat" << endl;
    H /= N; H2 /= N;
    cout << "VALORE FINALE: H media= " << H << "  errore= " << error(H, H2, N-1) << endl;

    //Normalizzazione istogramma
    for (int i=0; i<nbins; i++) {
        psi2_camp[i] /= (M * bin_L);
    }
    //Stampa su file
    ofstream fout2("Risultati/Psi2_isto.dat");
    for (int i=0; i<nbins; i++) {
        double x_center = -x_cut + (i + 0.5) * bin_L;
        fout2 << x_center << "\t" << psi2_camp[i] << endl;
    }

    return 0;

}