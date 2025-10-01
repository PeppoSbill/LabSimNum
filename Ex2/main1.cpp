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

//Funzione da integrare
double f(double x) {
    return M_PI*0.5*cos(x*M_PI*0.5);
}

//Campionamento densità di probabilità Gaussiana troncata
double sample_gauss(Random &rng, double sigma) {
    double r;
    do {r=fabs(rng.Gauss(0.0,sigma));} while(r >= 1.0);
    return r;
}

//Funzione da integrare divisa per la densità di probabilità
double new_f(double x, double sigma, double norm) {
    double p_x = exp(-x*x/(2.0*sigma*sigma))/(sqrt(2.0*M_PI)*sigma*norm);
    return f(x)/p_x;
}

int main() {

    int M=100000;   //Numero x generati
    int N=100;  //Numero blocchi
    int L=(M/N); //x per blocco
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

    double sum = 0;
    double su2 = 0;

    //Integrale con campionamento uniforme

    ofstream fout("integrale_unif.dat");
    fout << "#Block <I>      sigmaI" << endl;

    for(int i=1; i<=N; i++) {

        double x;
        double av = 0;

        for(int j=0; j<L; j++) {
            x = ran.Rannyu();
            av += f(x);
        }

        av/=L;
        sum += av;
        su2 += av*av;

        fout << i << "\t   " << sum/i << "\t" << error(sum/i,su2/i,i-1) << endl;

    }

    //Integrale con importance sampling: Gaussiana (mu=0, sigma=0.5) troncata in [0,1]

    double sigma = 0.5;
    double norm = 0.5 * erf(1.0/(sqrt(2.0)*sigma));

    sum = 0;
    su2 = 0;

    ofstream fout2("integrale_imp_samp.dat");
    fout2 << "#Block <I>      sigmaI" << endl;

    for(int i=1; i<=N; i++) {

        double x;
        double av = 0;

        for(int j=0; j<L; j++) {
            x = sample_gauss(ran, sigma);
            av += new_f(x, sigma, norm);
        }

        av/=L;
        sum += av;
        su2 += av*av;

        fout2 << i << "\t   " << sum/i << "\t" << error(sum/i,su2/i,i-1) << endl;

    }

    return 0;

}