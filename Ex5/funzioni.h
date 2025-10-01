#pragma once

#include <iostream>
#include <cmath>
#include <fstream>

using namespace std;


double R(double p[]) {
    return sqrt(pow(p[0],2.)+pow(p[1],2.)+pow(p[2],2.));
}

double Theta(double p[]) {
    return acos(p[2]/R(p));
}

double Phi(double p[]) {
    return atan2(p[1],p[0]);
}

void Print_point(double p[], double d) {
    for(int i=0; i<d; i++) {
        cout << p[i] << " ";
    }
    cout << endl;
}

void Print_point(double p[], double d, ofstream &fout) {
    for(int i=0; i<d; i++) {
        fout << p[i] << " ";
    }
    fout << endl;
}

double error(double AV, double AV2, int n) {
    if(n==0) return 0;
    else {
        return sqrt((AV2 - AV*AV)/n);
    }
}