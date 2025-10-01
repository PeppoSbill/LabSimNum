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

//Quadrato della distanza dall'origine
double distance_2(double p[]) {
    return p[0]*p[0] + p[1]*p[1] + p[2]*p[2];
}

//Aggiorna la posizione dopo uno spostamento con coordinate sferiche
void aggiorna_p(double p[], double r, double theta, double phi) {
    
    double dx = r*sin(theta)*cos(phi);
    double dy = r*sin(theta)*sin(phi);
    double dz = r*cos(theta);

    p[0] += dx;
    p[1] += dy;
    p[2] += dz;
}

int main() {

    int M=100000;   //Numero RWs generati
    int steps=100;  //Numero steps per ogni RW
    int N=100;  //Numero blocchi
    int L=(M/N);//RWs per blocco

    double p[M][3];    //Posizioni nello spazio
    double r = 1.0; //Lunghezza spostamenti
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
            p[i][j] = 0.0;
        }
        d[i] = 0.0;
    }

    double sum;
    double su2;
    ofstream fout("RW_free.dat");
    fout << "#step <R_N>   sigma" << endl;

    for(int t=1; t<=steps; t++) {

        sum = 0; 
        su2 = 0;

        for(int i=0; i<N; i++) {

            double av = 0;

            for(int j=0; j<L; j++) {
                int k = i*L + j;
                double theta = ran.Rannyu(0.0,M_PI);
                double phi = ran.Rannyu(0.0,2.0*M_PI);
                aggiorna_p(p[k],r,theta,phi);
                d[k] = distance_2(p[k]);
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