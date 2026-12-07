#include "clase.hpp"
#include "claseHeuristica.hpp"
#include "comparador.hpp"
#include <string>
#include <stack>
#include <queue>
#include <unordered_map>

class solucionAlgoritmoA{
public:
    static vector<Tablero> resolver(const Tablero& inicio, const Tablero& meta, const Heuristica* heuristica, int maxNodos = 25000){
        vector<Tablero> mov;
        if (!inicio.tieneSolucion(meta)) {
            return mov;
        }

        priority_queue<NodoEstado, vector<NodoEstado>, CompararNodo> listaTableros;
        unordered_map<string, int> mejorG;
        unordered_map<string, Tablero> padre;

        string hashInicio = inicio.serializar();
        int distHeuristica = heuristica->calcular(inicio,meta);

        listaTableros.push(NodoEstado(inicio, 0, distHeuristica));
        mejorG[hashInicio] = 0;

        Tablero mejorTableroAlcanzado = inicio;
        int mejorH = distHeuristica;
        bool encontrado = false;
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};
        int nodosExplorados = 0;

        while(!listaTableros.empty() && nodosExplorados < maxNodos){
            NodoEstado actual = listaTableros.top();
            listaTableros.pop();
            string hashActual = actual.estado.serializar();

            if (actual.g > mejorG[hashActual]) {
                continue;
            }

            nodosExplorados++;

            if (actual.h < mejorH) {
                mejorH = actual.h;
                mejorTableroAlcanzado = actual.estado;
            }

            if (actual.g >= 26) continue;

            int rVacia = actual.estado.getfilaVacia();
            int cVacia = actual.estado.getcolumnaVacia();

        }
    }
};