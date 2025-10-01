#include <iostream>
#include <iomanip>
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

//Quadrato della distanza dall'origine di un punto nel reticolo con passo a
double distance_2(int p[], double a) {

    double x = double(p[0])*a;
    double y = double(p[1])*a;
    double z = double(p[2])*a;

    return x*x + y*y + z*z;
}

int main() {

    int M=100000;   //Numero RWs generati
    int steps=100;  //Numero steps per ogni RW
    int N=100;  //Numero blocchi
    int L=(M/N);//RWs per blocco

    int p[M][3];    //Posizioni nel reticolo
    double a = 1.0; //Passo del reticolo
    double d[M];    //Distanze dall'origine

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

    //Posizione iniziale = origine:
    for(int i=0; i<M; i++) {
        for(int j=0; j<3; j++) {
            p[i][j] = 0;
        }
        d[i] = 0;
    }

    double sum;
    double su2;
    ofstream fout("RW_lattice.dat");
    fout << "#step <R_N>   sigma" << endl;

    for(int t=1; t<=steps; t++) {

        sum = 0; 
        su2 = 0;

        for(int i=0; i<N; i++) {

            double av = 0;

            for(int j=0; j<L; j++) {
                int k = i*L + j;
                int index = ran.Integer(0,2); //x, y oppure z
                int dir;    //Avanti o indietro
                if(ran.Rannyu()<0.5) dir = 1;
                else dir = -1;
                p[k][index] += dir;
                d[k] = distance_2(p[k], a);
                av += d[k];
            }

            av/=L;
            sum += av;
            su2 += av*av;
        }

        sum/=N;
        su2/=N;
        double rad_r2 = sqrt(sum);

        fout << t << "\t  " << fixed << setprecision(5) << rad_r2 << " " << error(sum, su2, N-1)/(2.0*rad_r2) << endl;
        //Ho propagato l'incertezza sulla radice
    }

    return 0;
}