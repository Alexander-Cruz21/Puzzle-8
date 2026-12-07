#pragma once
#include "clase.hpp"
using namespace std;
class Heuristica {
    public: 
    virtual ~Heuristica(){}
    virtual int calcular(const Tablero &actual, const Tablero& meta)const =0;
    virtual string getNombre()const =0;
};
class HeuristicaManhattan : public Heuristica{
    public: 
    int calcular(const Tablero &actual, const Tablero&meta) const override {
        int summaMan=0;
        for(int r=0; r<3; r++){
            for(int c=0; c<3; c++){
                int ficha = actual.getValor(r,c);
                if(ficha!=0){
                    int renglonMeta, columnaMeta;
                    meta.buscarFicha(ficha, renglonMeta, columnaMeta);
                    summaMan+=abs(r-renglonMeta)+ abs(c- columnaMeta);
                }
            }
        }
        return summaMan;
    }
    string getNombre()const override{ return "Distancia Manhattan"; }
};
class HeuristicaHamming : public Heuristica {
    public:
        int calcular(const Tablero &actual, const Tablero &meta) const override {
            int malColocadas=0;
            for(int r=0; r<3; r++){
            for(int c=0; c<3; c++){
                int ficha = actual.getValor(r,c);
                if(ficha!=0&& ficha !=meta.getValor(r,c)){
                    malColocadas++;
                }
            }
        }
        return malColocadas;
    }
    string getNombre()const override { return "Hamming (mal Colocadas)";}
};
