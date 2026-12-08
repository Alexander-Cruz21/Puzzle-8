#define ALLEGRO_NO_MAGIC_MAIN
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "graficos.hpp"
#include "menu.hpp"
#include "modoJuego.hpp"
#include "pantallaPuntaje.hpp"
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand((unsigned int)time(nullptr));
    if (!al_init()) {
        cerr << "Error al inicializar Allegro 5.\n";
        return -1;
    }
    al_install_keyboard();
    al_install_mouse();
    al_init_primitives_addon();
    al_init_font_addon();

    ALLEGRO_DISPLAY* ventanaPrincipal = al_create_display(ANCHO_VENTANA, ALTO_VENTANA);
    if (!ventanaPrincipal) {
        cerr << "Error al crear la ventana" << endl;
        return -1;
    }
    al_set_window_title(ventanaPrincipal, "8-Puzzle - Estructuras de Datos II");

    ALLEGRO_FONT* fuenteTexto = al_create_builtin_font();
    ALLEGRO_TIMER* temporizador = al_create_timer(1.0 / 60.0);
    ALLEGRO_EVENT_QUEUE* colaEventos = al_create_event_queue();

    al_register_event_source(colaEventos, al_get_display_event_source(ventanaPrincipal));
    al_register_event_source(colaEventos, al_get_keyboard_event_source());
    al_register_event_source(colaEventos, al_get_mouse_event_source());
    al_register_event_source(colaEventos, al_get_timer_event_source(temporizador));

    MotorJuego motorJuego;
    motorJuego.setPantalla(new MenuPrincipal(&motorJuego));

    al_start_timer(temporizador);
    bool necesitaRedibujar = true;

    while (motorJuego.estaActivo()) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(colaEventos, &evento);

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            motorJuego.cerrarJuego();
        } else if (evento.type == ALLEGRO_EVENT_TIMER) {
            motorJuego.getPantallaActual()->actualizar();
            necesitaRedibujar = true;
        } else {
            motorJuego.getPantallaActual()->manejarEventos(evento);
        }

        PantallaDestino pantallaPendiente = motorJuego.getPantallaPendiente();
        if (pantallaPendiente != PANTALLA_NINGUNA) {
            switch (pantallaPendiente) {
                case PANTALLA_MENU:
                    motorJuego.setPantalla(new MenuPrincipal(&motorJuego));
                    break;
                case PANTALLA_MODO_MANUAL:
                    motorJuego.setPantalla(new ModoManual(&motorJuego));
                    break;
                case PANTALLA_MODO_INTELIGENTE:
                    motorJuego.setPantalla(new ModoInteligente(&motorJuego));
                    break;
                case PANTALLA_PUNTAJES:
                    motorJuego.setPantalla(new PantallaPuntajes(&motorJuego));
                    break;
                default:
                    break;
            }
            necesitaRedibujar = true;
        }
        if (necesitaRedibujar && al_is_event_queue_empty(colaEventos)) {
            necesitaRedibujar = false;
            motorJuego.getPantallaActual()->dibujar(fuenteTexto);
            al_flip_display();
        }
    }

    al_destroy_event_queue(colaEventos);
    al_destroy_timer(temporizador);
    al_destroy_font(fuenteTexto);
    al_destroy_display(ventanaPrincipal);

    return 0;
}