#include <iostream>
#include <cmath>
#include <fstream>
#include "../PRNG/random.h"

using namespace std;

double error(double AV, double AV2, int n) {
    if(n==0) return 0;
    else {
        return sqrt((AV2 - AV*AV)/n);
    }
}

int main() {

    int M=100000;   //Numero tries generati
    int N=100;  //Numero blocchi
    int L=(M/N);//Tries per blocco
    int steps = 100; //Step temporali

    double s_0 = 100.0;
    double T = 1.0;
    double K = 100.0;
    double r = 0.1;
    double sigma = 0.25;

    double dt = T/steps;

    double C[M];
    double P[M];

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

    //Call Option:

    ofstream fout_C("CallOpt_discret.dat");
    fout_C << "#Block <C>      sigma_C" << endl;

    for(int i=0; i<M; i++) {
        double Z = ran.Gauss(0,1);
        double s_t = s_0;
        for(int t=1; t<=steps; t++) {
            Z = ran.Gauss(0,1);
            s_t = s_t * exp((r-sigma*sigma/2)*dt + sigma*Z*sqrt(dt));
        }
        C[i] = exp(-r*T) * max(0.0,s_t-K);
    }

    double sum = 0;
    double su2 = 0;

    for(int i=0; i<N; i++) {

        double av = 0;

        for(int j=0; j<L; j++) {
            int k = i*L + j;
            av += C[k];
        }

        av/=L;
        sum += av;
        su2 += av*av;

        fout_C << i+1 << "\t   " << sum/(i+1) << "\t" << error(sum/(i+1),su2/(i+1),i) << endl;
    }
    
    //Put Option:

    ofstream fout_P("PutOpt_discret.dat");
    fout_P << "#Block <C>      sigma_C" << endl;

    for(int i=0; i<M; i++) {
        double Z = ran.Gauss(0,1);
        double s_t = s_0;
        for(int t=1; t<=steps; t++) {
            Z = ran.Gauss(0,1);
            s_t = s_t * exp((r-sigma*sigma/2)*dt + sigma*Z*sqrt(dt));
        }
        P[i] = exp(-r*T) * max(0.0,K-s_t);
    }

    sum = 0;
    su2 = 0;

    for(int i=0; i<N; i++) {

        double av = 0;

        for(int j=0; j<L; j++) {
            int k = i*L + j;
            av += P[k];
        }

        av/=L;
        sum += av;
        su2 += av*av;

        fout_P << i+1 << "\t   " << sum/(i+1) << "\t" << error(sum/(i+1),su2/(i+1),i) << endl;
    }

    return 0;

}