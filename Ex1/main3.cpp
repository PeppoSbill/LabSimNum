#include <iostream>
#include <cmath>
#include <fstream>
#include "../PRNG/random.h"

using namespace std;

struct Point { double x,y; };

double error(double AV, double AV2, int n) {
    if(n==0) return 0;
    else {
        return sqrt((AV2 - AV*AV)/n);
    }
}

//Funzione che genera un versore nel piano
Point unit_vector(Random &rng) {

    double u = rng.Gauss(0.0,1.0);
    double v = rng.Gauss(0.0,1.0);
    double norm = sqrt(u*u + v*v);
    Point p = {u/norm, v/norm};

    return p;
}

//Funzione che aggiorna le coordinate degli estremi di un ago lanciato random
void lancia_ago(Point &p1, Point &p2, Random &rng, double l, double s) {

    Point P_m = {rng.Rannyu(0,s), rng.Rannyu(0,s)};
    Point v = unit_vector(rng);

    p1.x = P_m.x - (l/2)*v.x;
    p1.y = P_m.y - (l/2)*v.y;
    p2.x = P_m.x + (l/2)*v.x;
    p2.y = P_m.y + (l/2)*v.y;

    return;
}

//Funzione che restituisce 1 se l'ago interseca una linea, 0 altrimenti
int check_intersezioni(Point p1, Point p2, double s) {

    int check = 0;
    double ymin = min(p1.y,p2.y);
    double ymax = max(p1.y,p2.y);
    int k_min = static_cast<int>((ymin+s)/s);
    int k_max = static_cast<int>((ymax+s)/s);

    if(k_min!=k_max) check = 1;

    return check;
}

int main() {

    double d = 1.0; //Spaziatura tra le righe
    int n = 6; //Numero righe orizzontali
    double L = 0.7; //Lunghezza ago

    int N_tot = 1000000; //Numero lanci di ago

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

    double s = d*(n-1); //Dominio del punto medio dell'ago [0,d]
    Point P1; //Coordinate estremo 1 dell'ago
    Point P2; //Coordinate estremo 2
    int N_hit;

    ofstream fout("Risultati/pi_greco.txt");
    int N_b = 100; //Numero blocchi
    int N_thr = N_tot/N_b; //Lanci per blocco
    double sum_pi = 0;
    double su2_pi = 0;
    double err_pi = 0;

    for(int i=0; i<N_b; i++){

        N_hit = 0;

        for(int j=0; j<N_thr; j++) {
            lancia_ago(P1, P2, ran, L, s);
            N_hit += check_intersezioni(P1,P2,d);
        }
        double pi = 2.0*L*N_thr/(d*N_hit);

        sum_pi += pi;
        su2_pi += pi*pi;
        err_pi = error(sum_pi/(i+1), su2_pi/(i+1), i);

        fout << i+1 << " " << sum_pi/(i+1) << " " << err_pi << endl;
    }

    return 0;
}