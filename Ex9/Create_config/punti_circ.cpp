#include <iostream>
#include <fstream>
#include <cmath>
#include "../../PRNG/random.h"

using namespace std;

int main() {
    const int N = 34;      //Numero punti
    const double R = 100.0;  // Raggio circonferenza
    string file_name = "circ.txt"; //Nome file output

    //Generatore di numeri casuali
    Random ran;

    int seed[4];
    int p1, p2;
    ifstream Primes("../PRNG/primes64001.in");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
    } else cerr << "PROBLEM: Unable to open primes64001.in" << endl;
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


    ofstream fout(file_name);
    if (!fout) {
        cerr << "Errore: impossibile aprire il file " << file_name << endl;
        return -1;
    }

    for (int i = 0; i < N; i++) {
        double theta = ran.Rannyu(0, 2*M_PI);   //Angolo uniforme in [0, 2π)
        double x = R * cos(theta);
        double y = R * sin(theta);

        fout << x << " " << y << endl;
    }

    fout.close();
    cout << "Generati " << N << " punti in " << file_name << endl;

    return 0;
}