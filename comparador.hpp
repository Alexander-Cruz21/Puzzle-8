#pragma once
#include "clase.hpp"
#include <iostream>
using namespace std;

struct NodoEstado {
    Tablero estado;
    int g;
    int h;
    int f;

    NodoEstado(const Tablero& est, int costoG, int costoH) : estado(est), g(costoG), h(costoH), f(costoG + costoH) {}
};

struct CompararNodo {
    bool operator()(const NodoEstado& a, const NodoEstado& b) const {
        if (a.f != b.f) return a.f > b.f;
        return a.h > b.h;
    }
};