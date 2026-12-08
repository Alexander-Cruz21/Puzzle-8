#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
using namespace std;

struct registroJugador{
    string jugador;
    int puntuacionT;
};

class GestorPuntajes {
private:
    string rutaArchivo;

public:
    GestorPuntajes(string nombreArchivo = "puntajes.txt") : rutaArchivo(nombreArchivo) {}

    vector<registroJugador> cargarPuntajes() const {
        vector<registroJugador> listaPuntajes;
        ifstream archivoEntrada(rutaArchivo);

        if (!archivoEntrada.is_open()) {
            return listaPuntajes;
        }

        string lineaActual;
        while (getline(archivoEntrada, lineaActual)) {
            if (lineaActual.empty()) {
                continue;
            }

            stringstream flujoLinea(lineaActual);
            string nombreLeido;
            string textoPuntos;

            if (getline(flujoLinea, nombreLeido, '|') && getline(flujoLinea, textoPuntos, '|')) {
                registroJugador registro;
                registro.jugador = nombreLeido;
                registro.puntuacionT = stoi(textoPuntos);
                listaPuntajes.push_back(registro);
            }
        }
        archivoEntrada.close();

        sort(listaPuntajes.begin(), listaPuntajes.end(), [](const registroJugador& primero, const registroJugador& segundo) {
                 return primero.puntuacionT > segundo.puntuacionT;
             });

        return listaPuntajes;
    }

    void guardarPuntaje(string nombreJugador, int puntosGanados) {
        if (nombreJugador.empty()) {
            nombreJugador = "JUGADOR";
        }

        vector<registroJugador> listaPuntajes = cargarPuntajes();
        bool jugadorEncontrado = false;

        for (registroJugador& registro : listaPuntajes) {
            if (registro.jugador == nombreJugador) {
                registro.puntuacionT += puntosGanados;
                jugadorEncontrado = true;
                break;
            }
        }

        if (!jugadorEncontrado) {
            registroJugador nuevoRegistro;
            nuevoRegistro.jugador = nombreJugador;
            nuevoRegistro.puntuacionT = puntosGanados;
            listaPuntajes.push_back(nuevoRegistro);
        }

        sort(listaPuntajes.begin(), listaPuntajes.end(), [](const registroJugador& primero, const registroJugador& segundo) {
                 return primero.puntuacionT > segundo.puntuacionT;
        });

        ofstream archivoSalida(rutaArchivo, ios::trunc);
        if (archivoSalida.is_open()) {
            for (const registroJugador& registro : listaPuntajes) {
                archivoSalida << registro.jugador << "|" << registro.puntuacionT << endl;
            }
            archivoSalida.close();
        }
    }
};