#pragma once
#include <cctype>
#include "graficos.hpp"

class MenuPrincipal : public EstadoJuego{
private:
    Boton modoManual;
    Boton modoInteligente;
    Boton tablaPuntajes;
    Boton salir;
    string nombreJugador;
public:
    MenuPrincipal(MotorJuego* motor) : EstadoJuego(motor){
        nombreJugador = motorJuego->getNombreJugador();

        float centroX = (ANCHO_VENTANA - 280.0f) / 2.0f;
        modoManual = {centroX, 200, 280, 45, "1. MODO MANUAL"};
        modoInteligente = {centroX, 265, 280, 45, "2. MODO INTELIGENTE"};
        tablaPuntajes = {centroX, 330, 280, 45, "3. TABLA DE PUNTAJES"};
        salir = {centroX, 395, 280, 45, "4. SALIR"};
    }

    void manejarEventos(ALLEGRO_EVENT& evento)override{
        if(evento.type == ALLEGRO_EVENT_KEY_CHAR){
            int tecla = evento.keyboard.unichar;

            if(evento.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && !nombreJugador.empty()){
                nombreJugador.pop_back();
            } else if((tecla >= 'a' && tecla <= 'z') || (tecla >= 'A' && tecla <= 'Z') || (tecla >= '0' && tecla <= '9')){
                if (nombreJugador.size() < 12) {
                    nombreJugador += (char)toupper(tecla);
                }
            }

            if(nombreJugador.empty()){
                motorJuego->cambiarNombreJugador("JUGADOR1");
            } else {
                motorJuego->cambiarNombreJugador(nombreJugador);
            }
        }

        if(evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1) {
            int clicX = evento.mouse.x;
            int clicY = evento.mouse.y;

            if (modoManual.presionado(clicX, clicY)) {
                motorJuego->solicitarPantalla(PANTALLA_MODO_MANUAL);
            } else if (modoInteligente.presionado(clicX, clicY)) {
                motorJuego->solicitarPantalla(PANTALLA_MODO_INTELIGENTE);
            } else if (botonTablaPuntajes.presionado(clicX, clicY)) {
                motorJuego->solicitarPantalla(PANTALLA_PUNTAJES);
            } else if (botonSalir.presionado(clicX, clicY)) {
                motorJuego->cerrarJuego();
            }
        }
    }

    void actualizar() override {}

    void dibujar(ALLEGRO_FONT* fuenteTexto)override {
        al_clear_to_color(al_map_rgb(20, 20, 20));

        float centroVentanaX = ANCHO_VENTANA / 2.0f;
        ALLEGRO_COLOR blanco = al_map_rgb(255, 255, 255);
        ALLEGRO_COLOR gris = al_map_rgb(190, 190, 190);

        al_draw_text(fuenteTexto, blanco, centroVentanaX, 70, ALLEGRO_ALIGN_CENTRE, "PUZZLE-8");

        string etiquetaJugador = "Jugador (escribe con teclado): " + nombreJugador + "_";
        al_draw_text(fuenteTexto, gris, centroVentanaX, 130, ALLEGRO_ALIGN_CENTRE, etiquetaJugador.c_str());

        modoManual.dibujar(fuenteTexto);
        modoInteligente.dibujar(fuenteTexto);
        tablaPuntajes.dibujar(fuenteTexto);
        salir.dibujar(fuenteTexto);
    }
};