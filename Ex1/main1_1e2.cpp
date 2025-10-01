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

    int M=100000;   //Numero r generati
    int N=100;  //Numero blocchi
    int L=(M/N);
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

    double r[M];
    double av[N];
    double av2[N];


    //Parte 1 (integrale di r)


    for(int i=0;i<M;i++) {
        r[i]=ran.Rannyu();
    }

    double sum;

    for(int i=0;i<N;i++) {
        sum=0;
        for(int j=0;j<L;j++) {
            int k=j+i*L;
            sum += r[k];
        }
        av[i]=sum/L;
        av2[i]=av[i]*av[i];
    }

    double sum_t[N];
    double su2_t[N];
    double err_t[N];

    ofstream fout1("Risultati/integrale1.txt");

    for(int i=0; i<N; i++) {
        sum_t[i]=0;
        su2_t[i]=0;
        for(int j=0; j<=i; j++) {
            sum_t[i] += av[j];
            su2_t[i] += av2[j];
        }
        sum_t[i]/=(i+1);
        su2_t[i]/=(i+1);
        err_t[i] = error(sum_t[i], su2_t[i], i);

        fout1 << i+1 << " " << sum_t[i] << " " << err_t[i] << endl;
    }


    //Parte 2 (integrale di sigma^2)


    for(int i=0;i<M;i++) {
        r[i]=ran.Rannyu();
    }

    for(int i=0;i<N;i++) {
        sum=0;
        for(int j=0;j<L;j++) {
            int k=j+i*L;
            sum += pow(r[k]-0.5, 2);
        }
        av[i]=sum/L;
        av2[i]=av[i]*av[i];
    }

    ofstream fout2("Risultati/integrale2.txt");

    for(int i=0; i<N; i++) {
        sum_t[i]=0;
        su2_t[i]=0;
        for(int j=0; j<=i; j++) {
            sum_t[i] += av[j];
            su2_t[i] += av2[j];
        }
        sum_t[i]/=(i+1);
        su2_t[i]/=(i+1);
        err_t[i] = error(sum_t[i], su2_t[i], i);

        fout2 << i+1 << " " << sum_t[i] << " " << err_t[i] << endl;
    }
    

    return 0;

}