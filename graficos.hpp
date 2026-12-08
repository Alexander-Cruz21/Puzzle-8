#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <string>
#include "clase.hpp"
#include "puntajes.hpp"
using namespace std;

const int ANCHO_VENTANA = 800;
const int ALTO_VENTANA = 600;

enum PantallaDestino{
    PANTALLA_NINGUNA,
    PANTALLA_MENU,
    PANTALLA_MODO_MANUAL,
    PANTALLA_MODO_INTELIGENTE,
    PANTALLA_PUNTAJES
};

struct Boton{
    float x;
    float y;
    float ancho;
    float alto;
    string texto;

    bool presionado(int clicX, int clicY) const {
        return clicX >= posicionX && clicX <= posicionX + ancho && clicY >= posicionY && clicY <= posicionY + alto;
    }

    void dibujar(ALLEGRO_FONT* fuenteTexto) const {
        ALLEGRO_COLOR colorRelleno = al_map_rgb(60, 60, 60);
        ALLEGRO_COLOR colorBorde = al_map_rgb(220, 220, 220);
        ALLEGRO_COLOR colorTexto = al_map_rgb(255, 255, 255);

        al_draw_filled_rectangle(x, y,x + ancho, y + alto, colorRelleno);
        al_draw_rectangle(x, y,x + ancho, y + alto, colorBorde, 2.0f);
        al_draw_text(fuenteTexto, colorTextox + ancho / 2.0f, y + (alto / 2.0f) - 4.0f, ALLEGRO_ALIGN_CENTRE, texto.c_str());
    }
};

inline void dibujarTablero(const Tablero& tablero, float inicioX, float inicioY, float tamanoCelda, ALLEGRO_FONT* fuenteTexto) {
    ALLEGRO_COLOR colorFicha = al_map_rgb(70, 110, 150);
    ALLEGRO_COLOR colorEspacioVacio = al_map_rgb(35, 35, 35);
    ALLEGRO_COLOR colorBorde = al_map_rgb(230, 230, 230);
    ALLEGRO_COLOR colorNumero = al_map_rgb(255, 255, 255);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float celdaX1 = inicioX + j * tamanoCelda;
            float celdaY1 = inicioY + i * tamanoCelda;
            float celdaX2 = celdaX1 + tamanoCelda;
            float celdaY2 = celdaY1 + tamanoCelda;

            int numeroFicha = tablero.getValor(i, j);

            if (numeroFicha != 0) {
                al_draw_filled_rectangle(celdaX1, celdaY1, celdaX2, celdaY2, colorFicha);
                al_draw_rectangle(celdaX1, celdaY1, celdaX2, celdaY2, colorBorde, 2.0f);

                string textoNumero = to_string(numeroFicha);
                al_draw_text(fuenteTexto, colorNumero, celdaX1 + tamanoCelda / 2.0f, celdaY1 + (tamanoCelda / 2.0f) - 4.0f, ALLEGRO_ALIGN_CENTRE, textoNumero.c_str());
            } else {
                al_draw_filled_rectangle(celdaX1, celdaY1, celdaX2, celdaY2, colorEspacioVacio);
                al_draw_rectangle(celdaX1, celdaY1, celdaX2, celdaY2, colorBorde, 1.0f);
            }
        }
    }
}
class MotorJuego;

class EstadoJuego{
protected:
    MotorJuego* motorJuego;

public:
    EstadoJuego(MotorJuego* motor) : motorJuego(motor) {}
    virtual ~EstadoJuego() {}

    virtual void manejarEventos(ALLEGRO_EVENT& evento) = 0;
    virtual void actualizar() = 0;
    virtual void dibujar(ALLEGRO_FONT* fuenteTexto) = 0;
};

class MotorJuego{
private:
    EstadoJuego* pantallaActual;
    PantallaDestino pantallaPendiente;
    GestorPuntajes puntajes;
    string nombreJugador;
    bool juego;

public:
    MotorJuego(): pantallaActual(nullptr), pantallaPendiente(PANTALLA_NINGUNA), nombreJugadorActual("JUGADOR1"), juegoActivo(true) {}

    ~MotorJuego(){
        if (pantallaActual != nullptr){
            delete pantallaActual;
        }
    }

    void setPantalla(EstadoJuego* nuevaPantalla){
        if (pantallaActual != nullptr){
            delete pantallaActual;
        }
        pantallaActual = nuevaPantalla;
        pantallaPendiente = PANTALLA_NINGUNA;
    }

    void solicitarPantalla(PantallaDestino destino){
        pantallaPendiente = destino;
    }

    PantallaDestino getPantallaPendiente()const{
        return pantallaPendiente;
    }

    EstadoJuego* getPantallaActual()const{
        return pantallaActual;
    }

    GestorPuntajes& getPuntajes(){
        return puntajes;
    }

    string getNombreJugador()const{
        return nombreJugador;
    }

    void cambiarNombreJugador(const string& nuevoNombre){
        nombreJugador = nuevoNombre;
    }

    bool estaActivo()const{
        return juego;
    }

    void cerrarJuego(){
        juego = false;
    }
};