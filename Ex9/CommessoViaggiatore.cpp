#include "CommessoViaggiatore.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>

using namespace std;

void Percorso :: create(int nc, Random &ran) {

    n = nc;
    p.resize(n);
    p_new.resize(n);
    for(int i=0; i<n; i++) {
        p(i)=i+1;
    }
    for(int i=0; i<n; i++) {
        mutation_X(1,ran);
    }
    check();
}

void Percorso :: swap(int i, int j) { int dep = p(i); p(i)=p(j); p(j)=dep; }

void Percorso::check() {

    bool error_found = false;
    if(p(0) != 1) {
        cerr << "Errore: la prima città non è al primo posto" << endl;
        error_found = true;
    }

    vector<bool> visited(n, false); //Smart verifica duplicati

    for(int i = 0; i < n; i++) {
        int city = p(i);
        if(city < 1 || city > n) {
            cerr << "Errore: città " << city << " fuori range [1," << n << "]" << endl;
            error_found = true;
        }
        if(visited[city - 1]) {
            cerr << "Errore: città " << city << " ripetuta" << endl;
            error_found = true;
        }
        visited[city - 1] = true;
    }

    for(int i = 0; i < n; i++) {
        if(!visited[i]) {
            cerr << "Errore: città " << (i+1) << " mancante nel percorso" << endl;
            error_found = true;
        }
    }

    if(error_found) {
        cerr << "Percorso incriminato: ";
        for(int i = 0; i < n; i++) {
            cerr << p(i) << " ";
        }
        cerr << endl;
        exit(-1);
    }
}


void Percorso :: mutation_X(int m, Random &ran) {

    int a = n - (2*m);
    int b = a * (a+1) / 2;  //Totale di scambi possibili
    int R = ran.Integer(1,b);
    int R1 = 1; //Indice primo elemento del primo gruppo da m geni consecutivi
    int c = a-1;
    while(R>a) {
        a += c; c--; R1++;
    }
    a -= c;
    int R2 = R1 + m + (R-a); //Indice primo elemento secondo gruppo
    for(int i=0; i<m; i++) {
        swap(R1+i,R2+i);
    } 
}

void Percorso :: mutation_R(int m, Random &ran) {

    int R = ran.Integer(1,n-m);
    for(int i=0; i<m/2; i++) {
        swap(R+i,R+m-i-1);
    }
}

void Percorso :: mutation_S(int m, Random &ran) {

    int R = ran.Integer(1,n-m);
    int kp = n-m-R; //Di quanto posso spostarmi a dx
    int kn = 1-R;   //Di quanto posso spostarmi a sx
    int shift = ran.Integer(kn,kp);
    if(shift<0) {
        for(int i=0; i<m; i++) {
            swap(R+i,R+i+shift);
        }
    } else {
        for(int i=m-1; i>=0; i--) {
            swap(R+i,R+i+shift);
        }
    }
}

void Percorso :: evaluate(mat d) {

    L = 0;
    for(int i=0; i<n-1; i++) {
        L += d(p(i)-1,p(i+1)-1);
    }
    L += d(p(0)-1,p(n-1)-1); //Distanza tra prima e ultima
}


void Popolazione :: inizialize() {

    int seed[4];
    int p1, p2;
    ifstream Primes("../PRNG/primes64001.in");
    if (Primes.is_open()){
        Primes >> p1 >> p2 ;
    } else cerr << "PROBLEM: Unable to open primes64001.in" << endl;
    Primes.close();

    ifstream input("../PRNG/seed.in");
    string property;
    if(input.is_open()){
        while ( !input.eof() ){
            input >> property;
            if( property == "RANDOMSEED" ){
                input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
                rng.SetRandom(seed,p1,p2);
            }
        }
        input.close();
    } else cerr << "PROBLEM: Unable to open seed.in" << endl;

    ifstream param("INPUT/input_param.txt");
    if(param.is_open()) {
        param >> n_city;
        param >> file_coordinate;
        param >> n_elementi;
        param >> file_percorso_finale;
    } else cerr << "PROBLEM: Unable to open input_param.txt" << endl;

    percorsi.resize(n_elementi);  
    for(int i=0; i<n_elementi; i++) {
        percorsi[i].create(n_city, rng);  
    }

    cout << n_elementi << " percorsi generati" << endl;

    input_city();

    evaluate();
}

void Popolazione :: input_city() {

    pos_x.set_size(n_city);
    pos_y.set_size(n_city);

    ifstream input_city(file_coordinate);
    if(!input_city.is_open()) {
        cerr << "Errore: impossibile aprire " << file_coordinate << endl;
        exit(-1);
    }
    for(int i=0; i<n_city; i++) {
        if(input_city.eof()) {
            cerr << "Il numero di città nel file " << file_coordinate << " non corrisponde" << endl; 
            exit(-1);
        } else {
            input_city >> pos_x(i); input_city >> pos_y(i);
        }
    } 
    double check;
    input_city >> check;
    if(!input_city.eof()) {
        cerr << "Il numero di città nel file " << file_coordinate << " non corrisponde" << endl;
    }

    cout << n_city << " città caricate da " << file_coordinate << endl;

    distanze2.set_size(n_city,n_city);

    for(int i=0; i<n_city-1; i++) {
        for(int j=i+1; j<n_city; j++) {
            distanze2(i,j) = pow(pos_x(i)-pos_x(j), 2) + pow(pos_y(i)-pos_y(j), 2);
            distanze2(j,i) = distanze2(i,j);
        }
        distanze2(i,i) = 0;
    }
    distanze2(n_city-1,n_city-1) = 0;

    cout << "Distanze tra città calcolate!" << endl;
}

void Popolazione :: evaluate() {

    for(int i=0; i<n_elementi; i++) {
        percorsi[i].evaluate(distanze2);
    }
}

void Popolazione :: sorting() {

    sort(percorsi.begin(), percorsi.end(),
         [](const Percorso& p1, const Percorso& p2) { return p1.Get_L() < p2.Get_L(); });
}

int Popolazione :: selection() {

    double r = rng.Rannyu();
    int i = static_cast<int>(n_elementi*pow(r,p_sort));
    return i;
}

void Popolazione :: cross2(int i, int j, int k) {

    int t = rng.Integer(2,n_city-1); //Punto del taglio (prima di t)

    vector<bool> used1(n_city, false);
    vector<bool> used2(n_city, false);

    for(int u=0; u<t; u++) { //Prima del taglio copio i genitori
        int v1 = percorsi[i].Get_p(u); 
        int v2 = percorsi[j].Get_p(u);

        percorsi[k].Set_p(u, v1);     
        percorsi[k+1].Set_p(u, v2);   

        used1[v1 - 1] = true;
        used2[v2 - 1] = true;
    }
    //Post taglio, figlio k
    int pos1 = t;
    for (int idx = 0; idx < n_city && pos1 < n_city; idx++) {
        int v = percorsi[j].Get_p(idx);
        if (!used1[v - 1]) {
            percorsi[k].Set_p(pos1, v);
            used1[v - 1] = true;
            pos1++;
        }
    }
    //Post taglio, figlio k+1
    int pos2 = t;
    for (int idx = 0; idx < n_city && pos2 < n_city; idx++) {
        int v = percorsi[i].Get_p(idx);
        if (!used2[v - 1]) {
            percorsi[k+1].Set_p(pos2, v);
            used2[v - 1] = true;
            pos2++;
        }
    }
}

void Popolazione :: crossover(double Pc) {

    for(int k=0; k<n_elementi; k=k+2) {

        int i = selection();
        int j = selection();
        while(i==j) { j = selection(); } 

        double check = rng.Rannyu();
        if(check < Pc) {
            cross2(i,j,k);
        } else {
            for(int t=0; t<n_city; t++) {
                percorsi[k].Set_p(t, percorsi[i].Get_p(t));
                percorsi[k+1].Set_p(t, percorsi[j].Get_p(t));
            }
        }
    }
    if(n_elementi%2==1) {
        int i = selection();
        for(int t=0; t<n_city; t++) {
            percorsi[n_elementi-1].Set_p(t, percorsi[i].Get_p(t));  
        } 
    }
    for(int k=0; k<n_elementi; k++) {
        percorsi[k].update();   
    }
}

void Popolazione :: mutations(double Px, double Pr, double Ps) {

    for(int k=0; k<n_elementi; k++) {
        double check = rng.Rannyu();
        int m;
        if(check < Px) {
            m = rng.Integer(1,n_city/2-1);
            percorsi[k].mutation_X(m,rng);
        }
        check = rng.Rannyu();
        if(check < Pr) {
            m = rng.Integer(2,n_city-1);
            percorsi[k].mutation_R(m,rng);
        }
        check = rng.Rannyu();
        if(check < Ps) {
            m = rng.Integer(1,n_city-2);
            percorsi[k].mutation_S(m,rng);
        }
    }
    for(int k=0; k<n_elementi; k++) {
        percorsi[k].check();
    }
}

double Popolazione :: Get_Lmean(int n) {

    double L_tot = 0;
    for(int i=0; i<n; i++) {
        L_tot += percorsi[i].Get_L();   
    }
    return L_tot/n;
}

double Popolazione :: finalize() {

    sorting(); //Per essere sicuri in caso non fosse già fatto

    ofstream fout(file_percorso_finale);
    if(!fout.is_open()) {
        cerr << "Errore: impossibile aprire " << file_percorso_finale << endl;
    }
    fout << "#Coordinate del percorso finale:" << endl;

    for(int i=0; i<n_city; i++) {
        int index = percorsi[0].Get_p(i)-1;  
        fout << pos_x(index) << "\t" << pos_y(index) << endl;
    }
    cout << "Percorso finale in " << file_percorso_finale << endl;

    return Get_Lmean(1);
}
