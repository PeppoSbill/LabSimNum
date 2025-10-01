#include "funzioni.h"
#include "../PRNG/random.h"

using namespace std;

double prob(double p[]) {

    double r = R(p);
    double th = Theta(p);
    double psi = r*exp(-r/2.0)*cos(th);

    return psi * psi;
}

bool metropolis_U(int d, double p[], Random &rng, double delta) {

    bool accept = 1;
    double newp[d];
    for(int i=0; i<d; i++) {
        newp[i]=rng.Rannyu(p[i]-delta,p[i]+delta);
    }
    
    double check = rng.Rannyu();
    
    if(check < prob(newp)/prob(p)) {
        for(int i=0; i<d; i++) {
            p[i] = newp[i];
        }
    } else {
        accept = 0;
    }

    return accept;
}

int main(int argc, char *argv[]) {

    int M; //Numero lanci
    int N; //Numero blocchi
    double p[3]; //Punto di partenza
    double delta;//Delta tentativo uniforme

    ifstream fin("input.dat");
    if(fin.is_open()) {
        fin >> M >> N;
        for(int i=0; i<3; i++) {
            fin >> p[i];
        }
        fin >> delta;
    } else {
        cerr << "Impossibile aprire file input.dat" << endl;
        return -1;
    }

    int L=M/N; //Lanci per blocco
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

    //Equilibrazione
    for(int i=0; i<10000; i++) {
        metropolis_U(3,p,ran,delta);
    }

    string file_r = "r_psi210_U.dat";
    string file_p = "Punti_campionati.txt";
    ofstream fout(file_r);
    ofstream fp(file_p);
    fout << "#Block <r>      sigma_r" << endl;

    double r = 0;
    double r2 = 0;
    double r_sum, r_av;

    int accettazioni = 0;
    int counter_print = 0; //Stampo coordinate ogni 1000 punti accettati

    for(int i=1; i<=N; i++) {
        r_sum = 0;
        r_av = 0;
        for(int j=0; j<L; j++) {
            if(metropolis_U(3,p,ran,delta)) {
                accettazioni++;
                if(counter_print%1000==0){
                    Print_point(p,3,fp);
                }
                counter_print++;
            }
            r_sum+=R(p);
        }
        r_av=r_sum/L;
        r += r_av;
        r2 += r_av*r_av;
        fout << i << "\t   " << r/i << "\t" << error(r/i, r2/i, i-1) << endl;
    }

    cout << "<r> in funzione del blocco nel file " << file_r << endl;
    cout << "Rate accettazioni = " << (double)accettazioni/M << endl;
    cout << "Alcuni dei punti campionati nel file " << file_p << endl;

    return 0;

}