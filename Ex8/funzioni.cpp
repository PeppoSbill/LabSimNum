#include "funzioni.h"

using namespace std;

double Psi::Eval(double x) {
    return exp(-pow( x -_mu, 2)/(2.0*_sigma2)) + exp(-pow( x +_mu, 2)/(2.0*_sigma2));
}

double Psi::Eval2(double x) {
    double psi = Eval(x);
    return psi * psi;
}

double Psi::Hamiltonian() {

    double V = pow(_x, 4) - 2.5*pow(_x, 2);

    double a = exp(-pow(_x-_mu, 2)/(2.0*_sigma2));
    double b = exp(-pow(_x+_mu, 2)/(2.0*_sigma2));
    double T = -0.5/pow(_sigma2, 2)*(_x*_x + _mu*_mu - _sigma2 - 2.0*_x*_mu*(a-b)/(a+b));

    return V + T;
}

bool Psi::Metropolis(Random &ran, double delta) {

    bool accept = false;

    double new_x = ran.Rannyu(_x-delta,_x+delta); //Mossa proposta
    
    double new_psi2 = Eval2(new_x);
    double check = ran.Rannyu();
    
    if(check < new_psi2/_psi2) {
        _x = new_x;
        _psi2 = new_psi2;
        accept= true;
    } 

    return accept;
}

double H_medio(Psi &psi, Random &ran, double &err, double &acc) {

    int M=100000;
    int N = 50;     
    int L=M/N;

    int delta = 2.6;
    
    double H = 0;
    double H2 = 0;
    double H_sum, H_av;
    int accettazioni = 0;

    //termalizzazione
    for(int i = 0; i < 1000; i++) psi.Metropolis(ran, delta);

    for(int i=1; i<=N; i++) {
        H_sum = 0;
        H_av = 0;
        for(int j=0; j<L; j++) {
            if(psi.Metropolis(ran,delta)) {
                accettazioni++;
            }
            H_sum += psi.Hamiltonian();
        }
        H_av=H_sum/L;
        H += H_av;
        H2 += H_av*H_av;
    }
    H /= N; H2 /= N;

    acc = double(accettazioni)/M;
    err = error(H, H2, N-1);

    return H;
}

double error(double AV, double AV2, int n) {
    if(n==0) return 0;
    else {
        return sqrt((AV2 - AV*AV)/n);
    }
}