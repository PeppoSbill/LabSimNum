#pragma once

#include <iostream>
#include <cmath>
#include <fstream>
#include "../PRNG/random.h"

class Psi{

    public:

    Psi(double x, double mu, double sigma) {
        _x = x; _mu = mu; _sigma = sigma;_sigma2= sigma * sigma;
        _psi2 = Eval2(x);
    }

    void Set_x(double x) { _x = x; _psi2 = Eval2(x); }
    double Get_x() { return _x; }

    void Set_mu(double mu) { _mu = mu; }
    double Get_mu() { return _mu; }

    void Set_sigma(double sigma) { _sigma = sigma; _sigma2 = sigma * sigma; }
    double Get_sigma() { return _sigma; }
    double Get_sigma2() { return _sigma2; }

    double Eval(double x);
    double Eval2(double x);

    double Hamiltonian();

    bool Metropolis(Random &ran, double delta);

    private:

    double _x, _mu, _sigma, _sigma2;
    double _psi2; //Tengo in memoria il precedente modulo quadro per non ricalcolarlo
};

double H_medio(Psi &psi, Random &ran, double &error, double &acc);

double error(double AV, double AV2, int n);