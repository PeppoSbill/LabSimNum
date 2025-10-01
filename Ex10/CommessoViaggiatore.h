#pragma once

#include <armadillo>
#include <vector>
#include "../PRNG/random.h"

using namespace std;
using namespace arma;

class Percorso {

    private:

    int n; //Numero città
    Row<int> p; //Individuo: possibile percorso
    double L; //Costo del percorso (somma distanze al quadrato)
    Row<int> p_new; //Percorso della generazione successiva

    public:

    void create(int nc, Random &ran); //Genero un percorso random di dimensione nc
    void swap(int i, int j); //Scambio il gene i con j
    void check(); //Controllo validità percorso
    double Get_L() const { return L; }
    double Get_p(int i) const { return p(i); }

    Row<int> Get_p() { return p; } //Accesso totale e non solo con indice
    void Set_p(Row<int> p2) { p_new = p2; } //Setta p_new! Poi va fatto update

    //Mutazione di scambio: prendo m elementi consecutivi (m<n_city/2) e li scambio con altri m
    void mutation_X(int m, Random &ran); 
    //Mutazione di inversione: prendo m elementi consecutivi (m<n_city-1) e ne inverto l'ordine
    void mutation_R(int m, Random &ran);
    //Mutazione di spostamento: prendo m elementi consecutivi (m<n_city-1) e li sposto in un'altra posizione
    void mutation_S(int m, Random &ran);

    void Set_p(int i, int x) { p_new(i) = x; } //Setta p_new! Poi va fatto update
    //Calcolo L per la configurazione attuale
    void evaluate(mat d);
    //Aggiorno con la nuova configurazione della generazione successiva
    void update() { p = p_new; check(); }

};

class Popolazione {

    private:

    int n_elementi; //Numero individui nella simulazione
    int n_city; //Numero città
    string file_coordinate;
    string file_percorso_finale;
    Random rng; //Generatore numeri casuali
    vector <Percorso> percorsi; //Gli individui
    vec pos_x; //Coordinate x delle città
    vec pos_y; //Coordinate y delle città
    mat distanze2; //Matrice che raccoglie le distanze al quadrato tra le città
    double p_sort = 2.0; //Parametro in [1,+inf] che regola la selezione post sorting

    void input_city(); //Salva le coordinate delle città e crea la matrice distanze
    int selection(); //Restituisce un indice in [0,n_elementi-1], con maggiore probabilità per indici bassi
    void cross2(int i, int j, int k); //Da genitori i,j creo figli k,k+1

    public:

    void inizialize(int seed[4]); //Carica il numero di città, di individui e crea questi ultimi
    void Set_p_sort(double p) { p_sort = p; } //p grande => maggiore selezione dei migliori
    void evaluate(); //Calcolo L di tutti i percorsi

    int Get_n_city() { return n_city; }
    Row<int> Get_emigrant(int i) { return percorsi[i].Get_p(); } //Indice [0,n_elementi-1] dal migliore
    void Set_immigrant(Row<int> pv, int i); //Indice [0,n_elementi-1] dal peggiore

    void sorting();  //Riordino i percorsi in ordine crescente
    void crossover(double Pc); //Crossover su tutti gli elementi, con taglio casuale e probabilità Pc
    void mutations(double Px, double Pr, double Ps); //Mutazioni dei 3 tipi (X,R,S) su tutti gli elementi

    double Get_Lmean(int n); //Restituisce L mediato sui primi n elementi
    double finalize(); //Stampa su file le coord del percorso migliore e restituisce L_best

};

