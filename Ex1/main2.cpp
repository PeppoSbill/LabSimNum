#include <iostream>
#include <cmath>
#include <fstream>
#include "../PRNG/random.h"
#include "fmtlib.h"

using namespace std;

void all_dices(Random &rng, ofstream &f, int N, int m, int check) {

    double rand;
    double S_N;

    for(int i=0; i<N; i++) {
        S_N = 0;
        for(int j=0; j<m; j++) {
            if(check==0) {
                rand = rng.Rannyu();
            } else if(check==1) {
                rand = rng.Exp(1.0);
            } else if(check==2) {
                rand = rng.Lorentz(0,1.0);
            }
            S_N += rand;
        }
        S_N /= m;
        
        f << S_N << endl;
    }
}

int main() {

    int N = 10000; //Realizzazioni di S_N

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

    int val[4] = {1,2,10,100};

    for(int i=0; i<4; i++) {

        ofstream fout1(fmt::format("Risultati2/{}_std.txt", val[i]));
        ofstream fout2(fmt::format("Risultati2/{}_exp.txt", val[i]));
        ofstream fout3(fmt::format("Risultati2/{}_lor.txt", val[i]));

        all_dices(ran, fout1, N, val[i], 0);
        all_dices(ran, fout2, N, val[i], 1);
        all_dices(ran, fout3, N, val[i], 2);
        
    }

    return 0;

}