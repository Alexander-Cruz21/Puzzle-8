#pragma once
#include <vector>
#include <algorithm>
#include "graficos.hpp"

class PantallaPuntajes : public EstadoJuego {
private:
    vector<RegistroJugador> listaPuntajes;
    Boton menu;
public:
    PantallaPuntajes(MotorJuego* motor) : EstadoJuego(motor){
        listaPuntajes = motorJuego->obtenerGestorPuntajes().cargarPuntajes();
        float centroBotonX = (ANCHO_VENTANA - 220.0f) / 2.0f;
        menu = {centroBotonX, 510, 220, 42, "VOLVER AL MENU"};
    }
    void manejarEventos(ALLEGRO_EVENT& evento) override {
        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1) {
            if (menu.presionado(evento.mouse.x, evento.mouse.y)) {
                motorJuego->solicitarPantalla(PANTALLA_MENU);
            }
        }
    }

    void actualizar() override {}

    void dibujar(ALLEGRO_FONT* fuenteTexto) override {
        al_clear_to_color(al_map_rgb(20, 20, 20));

        float centroVentanaX = ANCHO_VENTANA / 2.0f;
        ALLEGRO_COLOR blanco = al_map_rgb(255, 255, 255);
        ALLEGRO_COLOR encabezado = al_map_rgb(180, 210, 255);

        al_draw_text(fuenteTexto, blanco, centroVentanaX, 50, ALLEGRO_ALIGN_CENTRE, "TABLA DE PUNTAJES");

        al_draw_text(fuenteTexto, encabezado, centroVentanaX, 100, ALLEGRO_ALIGN_CENTRE, "POSICION  -  JUGADOR  -  PUNTOS");

        if (listaPuntajes.empty()) {
            al_draw_text(fuenteTexto, blanco, centroVentanaX, 240, ALLEGRO_ALIGN_CENTRE, "Aun no hay puntajes registrados");
        } else {
            int maximoMostrar = min((int)listaPuntajes.size(), 10);
            for (int indice = 0; indice < maximoMostrar; indice++) {
                const RegistroJugador& registroActual = listaPuntajes[indice];
                float posicionTextoY = 140.0f + indice * 32.0f;

                string lineaPuntaje = to_string(indice + 1) + ".   " + registroActual.nombreJugador + "   -   " + to_string(registroActual.puntuacionTotal) + " pts   -   " + registroActual.fechaRegistro;
                al_draw_text(fuenteTexto, blanco, centroVentanaX, posicionTextoY, ALLEGRO_ALIGN_CENTRE, lineaPuntaje.c_str());
            }
        }
        menu.dibujar(fuenteTexto);
    }
};