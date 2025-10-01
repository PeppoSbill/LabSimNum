#include "funzioni.h"
#include <iomanip>

using namespace std;


int main() {

    double x = 2.0;
    double sigma = 1.0;
    double mu = 1.0;
    
    Psi psi(x,mu,sigma);
    Random ran;

    int seed[4];
    int p1, p2;
    ifstream Primes("../PRNG/primes64001.in");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
    } else cerr << "PROBLEM: Unable to open Primes" << endl;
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

    double H_new;       //<H>
    double error = 0;   //Errore su <H>
    double accept = 0;  //Accettazione su <H>
    double H_old = H_medio(psi, ran, error, accept);
    int accept_tot = 0; //Conteggio accettazione complessiva

    //Salvo i parametri migliori
    double H_save = H_old;
    double sigma_save = sigma;
    double mu_save = mu;

    double delta = 0.35; //Passo per sigma e mu
    double T = 1000.0;   //Temperatura iniziale

    ofstream fout("Risultati/Q_for_steps.dat");
    fout << "#Step      <H>        error_H accept  mu      sigma" << endl;
    
    for(int i=0; i<1000; i++) {

        if(i%20 == 0) {
            cout << "TEMPERATURA= " << T << endl;
        }

        for(int j=0; j<20; j++) {

            mu = psi.Get_mu();
            sigma = psi.Get_sigma();

            double mu_new = fabs(ran.Rannyu(mu-delta,mu+delta));
            double sigma_new = ran.Rannyu(sigma-delta,sigma+delta);

            if(sigma_new < 0.01) sigma_new = sigma; //Controllo anti delta

            double err_new;
            double acc_new;
            Psi psi_new(psi.Get_x(), mu_new, sigma_new);

            H_new = H_medio(psi_new, ran, err_new, acc_new);

            psi.Set_x(psi_new.Get_x());
        
            double check = ran.Rannyu();
        
            if(check < exp((H_old - H_new)/T)) {
                H_old = H_new;
                psi.Set_mu(mu_new);
                psi.Set_sigma(sigma_new);
                error = err_new;
                accept = acc_new;
                accept_tot++;
                if(H_old<H_save) {
                    H_save=H_old; sigma_save=psi.Get_sigma(); mu_save=psi.Get_mu();
                    cout << "H best= " << H_save << endl;
                }
            }
            //Scrittura file:
            fout << setw(6) << i*20+j << " " << fixed << setprecision(5) << setw(11) << H_old << " " << setw(10) 
                << error << " " << setw(7) << accept << " " << setw(7) << psi.Get_mu() << " " << setw(7) << psi.Get_sigma() << endl;
        }

        T *= 0.99;

    }

    H_old = H_medio(psi, ran, error, accept);
    
    cout << endl;
    cout << "Accettazione proposte: " << double(accept_tot)/20000 << endl;
    cout << "H finale= " << H_old << " ottenuta per sigma= " << psi.Get_sigma() << " e mu= " << psi.Get_mu() << endl;
    cout << "H best= " << H_save << " ottenuta per sigma= " << sigma_save << " e mu= " << mu_save << endl;

    return 0;

}