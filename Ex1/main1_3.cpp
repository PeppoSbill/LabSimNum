#include <iostream>
#include <cmath>
#include <fstream>
#include "../PRNG/random.h"

using namespace std;

int main() {

    int M = 100; //Suddivisioni intervallo [0,1]
    int n[M]; //Numero di valori in ogni sub intervallo
    int N = 10000; //Numero valori generati per ogni X_j
    double x[N];
    int k = 100; //Numero di X_j

    Random ran;

    int seed[4];
    int p1, p2;
    ifstream Primes("../PRNG/Primes");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
    } else cerr << "PROBLEM: Unable to open Primes" << endl;
    Primes.close();

    ifstream input("../PRNG/seed.in");
    string property;
    if (input.is_open()){
        while ( !input.eof() ){
            input >> property;
            if( property == "RANDOMSEED" ){
                input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
                ran.SetRandom(seed,p1,p2);
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

    ofstream fout("Risultati/chi_2.txt");
    int sub_in;
    double chi_2;
    double E_v = double(N)/M;

    for(int i=0; i<k; i++) {

        for(int j=0; j<M; j++) { 
            n[j] = 0; //reset
        }

        for(int j=0; j<N; j++) {
            x[j] = ran.Rannyu(); //Genero un valore in [0,1]
            sub_in = static_cast<int>(x[j]*M);
            n[sub_in]++; //Conto in quale intervallo cade il valore generato
        }

        chi_2 = 0;
        for(int j=0; j<M; j++) {
            chi_2 += pow(double(n[j])-E_v, 2);
        }
        chi_2 /= E_v;

        fout << chi_2 << endl;
    }

    return 0;

}