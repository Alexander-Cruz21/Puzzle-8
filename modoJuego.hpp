#pragma once
#include <vector>
#include <algorithm>
#include "graficos.hpp"
#include "clase.hpp"
#include "claseHeuristica.hpp"
#include "algoritmoA.hpp"

class ModoManual : public EstadoJuego {
private:
    Tablero tableroActual;
    Tablero tableroMeta;
    int cantidadMov;
    bool tableroAlcanzado;
    string mensajePantalla;

    float tableroX;
    float tableroY;
    float tamCelda;

    Boton reinicar;
    Boton menu;

    void iniciarPartida() {
        tableroActual = Tablero();
        tableroActual.mezclar(15);
        cantidadMov = 0;
        tableroAlcanzado = false;
        mensajePantalla = "Clic en una ficha pegada al vacio para moverla";
    }
public:
    ModoManual(MotorJuego* motor) : EstadoJuego(motor), cantidadMov(0), tableroAlcanzado(false), tableroX(250.0f), tableroY(120.0f), tamCelda(100.0f){
        reinicar  = {190, 490, 180, 40, "REINICIAR"};
        menu = {430, 490, 180, 40, "VOLVER AL MENU"};
        iniciarPartida();
    }

    void manejarEventos(ALLEGRO_EVENT& evento)override {
        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1) {
            int clicX = evento.mouse.x;
            int clicY = evento.mouse.y;

            float limiteDerecho = tableroX + tamCelda * 3.0f;
            float limiteInferior = tableroY + tamCelda * 3.0f;

            if (!tableroAlcanzado && clicX >= tableroX && clicX < limiteDerecho && clicY >= tableroY && clicY < limiteInferior){
                int columnaClic = (int)((clicX - tableroX) / tamCelda); //Convertir las cordenadas a j
                int filaClic = (int)((clicY - tableroY) / tamCelda);

                if (tableroActual.movPieza(filaClic, columnaClic)){
                    cantidadMov++;
                    if (tableroActual == tableroMeta){
                        tableroAlcanzado = true;
                        int puntosGanados = max(20, 150 - cantidadMov * 2);
                        motorJuego->getPuntajes().guardarPuntaje(motorJuego->getNombreJugador(), puntosGanados);
                        mensajePantalla = "GANASTE,  PUNTOS OBTENIDOS: " + to_string(puntosGanados);
                    }
                }
            }

            if (reinicar.presionado(clicX, clicY)) {
                iniciarPartida();
            } else if (menu.presionado(clicX, clicY)) {
                motorJuego->solicitarPantalla(PANTALLA_MENU);
            }
        }
    }

    void actualizar() override {}

    void dibujar(ALLEGRO_FONT* fuenteTexto) override {
        al_clear_to_color(al_map_rgb(20, 20, 20));

        float centroVentanaX = ANCHO_VENTANA / 2.0f;
        ALLEGRO_COLOR blanco = al_map_rgb(255, 255, 255);
        ALLEGRO_COLOR colorMensaje = tableroAlcanzado ? al_map_rgb(100, 220, 120) : al_map_rgb(200, 200, 200);

        al_draw_text(fuenteTexto, blanco, centroVentanaX, 35, ALLEGRO_ALIGN_CENTRE, "MODO MANUAL");

        string textoEstado = "Jugador: " + motorJuego->getNombreJugador() + "  |  Movimientos: " + to_string(cantidadMov);
        al_draw_text(fuenteTexto, blanco, centroVentanaX, 70, ALLEGRO_ALIGN_CENTRE, textoEstado.c_str());

        dibujarTablero(tableroActual, tableroX, tableroY, tamCelda, fuenteTexto);

        al_draw_text(fuenteTexto, colorMensaje, centroVentanaX, 450, ALLEGRO_ALIGN_CENTRE, mensajePantalla.c_str());
        reinicar.dibujar(fuenteTexto);
        menu.dibujar(fuenteTexto);
    }
};

class ModoInteligente : public EstadoJuego {
private:
    Tablero tableroActual;
    Tablero tableroMeta;
    Heuristica* heuristicaActiva;
    bool usandoManhattan;

    vector<Tablero> caminoSolucion;
    int indicePasoActual;
    bool solucion;
    int contadorCuadros;
    string mensajePantalla;

    float tableroX;
    float tableroY;
    float tamCelda;

    Boton mezclar;
    Boton resolver;
    Boton sigPaso;
    Boton menu;
    Boton b_heuristica;

    void mezclarTablero() {
        solucion = false;
        caminoSolucion.clear();
        indicePasoActual = 0;
        tableroActual = Tablero();
        tableroActual.mezclar(15);
        mensajePantalla = "Mueve las fichas o haz click en resolver";
    }

    void calcularSolucion() {
        solucion = false;
        caminoSolucion.clear();
        indicePasoActual = 0;

        if (!tableroActual.tieneSolucion(tableroMeta)) {
            mensajePantalla = "Esta configuracion no tiene solucion.";
            return;
        }

        caminoSolucion = solucionAlgoritmoA::resolver(tableroActual, tableroMeta, heuristicaActiva);

        if (caminoSolucion.size() > 1) {
            int totalPasos = (int)caminoSolucion.size() - 1;
            string nombreH = usandoManhattan ? "Manhattan" : "Hamming";
            mensajePantalla = "Solucion (" + nombreH + ") en " + to_string(totalPasos) + " pasos.";
            solucion = true;
            contadorCuadros = 0;
        } else {
            mensajePantalla = "El tablero ya esta resuelto.";
        }
    }

public:
    ModoInteligente(MotorJuego* motor) : EstadoJuego(motor), usandoManhattan(true), indicePasoActual(0), solucion(false), contadorCuadros(0), tableroX(250.0f), tableroY(115.0f),tamCelda(100.0f) {
        heuristicaActiva = new HeuristicaManhattan();

        mezclar = {80,  490, 145, 40, "MEZCLAR"};
        resolver = {245, 490, 145, 40, "RESOLVER (A*)"};
        sigPaso = {410, 490, 145, 40, "PASO SIGUIENTE"};
        menu = {575, 490, 145, 40, "VOLVER AL MENU"};
        b_heuristica = {260, 542, 280, 38, "HEURISTICA: MANHATTAN"};
        mezclarTablero();
    }

    ~ModoInteligente() override {
        delete heuristicaActiva;
    }

    void manejarEventos(ALLEGRO_EVENT& evento) override {
        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && evento.mouse.button == 1) {
            int clicX = evento.mouse.x;
            int clicY = evento.mouse.y;

            float limiteDerecho = tableroX + tamCelda * 3.0f;
            float limiteInferior = tableroY + tamCelda * 3.0f;

            if(clicX >= tableroX && clicX < limiteDerecho && clicY >= tableroY && clicY < limiteInferior){
                int columnaClic = (int)((clicX - tableroX) / tamCelda);
                int filaClic = (int)((clicY - tableroY) / tamCelda);
                if (tableroActual.movPieza(filaClic, columnaClic)) {
                    solucion = false;
                    caminoSolucion.clear();
                    indicePasoActual = 0;
                    mensajePantalla = "Tablero modificado, presiona RESOLVER (A*) cuando quieras.";
                }
            }

            if(mezclar.presionado(clicX, clicY)){
                mezclarTablero();
            } else if (resolver.presionado(clicX, clicY)){
                calcularSolucion();
            } else if (sigPaso.presionado(clicX, clicY)){
                solucion = false;
                if (indicePasoActual + 1 < (int)caminoSolucion.size()) {
                    indicePasoActual++;
                    tableroActual = caminoSolucion[indicePasoActual];
                }
            } else if (b_heuristica.presionado(clicX, clicY)){
                delete heuristicaActiva; // Libera la heuristica anterior
                usandoManhattan = !usandoManhattan;

                if (usandoManhattan) {
                    heuristicaActiva = new HeuristicaManhattan();
                    b_heuristica = {260, 542, 280, 38, "HEURISTICA: MANHATTAN"};
                    mensajePantalla = "Heuristica cambiada a Manhattan.";
                } else {
                    heuristicaActiva = new HeuristicaHamming();
                    b_heuristica = {260, 542, 280, 38, "HEURISTICA: HAMMING"};
                    mensajePantalla = "Heuristica cambiada a Hamming.";
                }
            } else if (menu.presionado(clicX, clicY)){
                motorJuego->solicitarPantalla(PANTALLA_MENU);
            }
        }
    }

    void actualizar() override {
        if (solucion && caminoSolucion.size() > 1) {
            contadorCuadros++;
            if (contadorCuadros >= 30){
                contadorCuadros = 0;
                if (indicePasoActual + 1 < (int)caminoSolucion.size()){
                    indicePasoActual++;
                    tableroActual = caminoSolucion[indicePasoActual];
                }else{
                    solucion = false;
                    mensajePantalla = "Solucion completada.";
                }
            }
        }
    }

    void dibujar(ALLEGRO_FONT* fuenteTexto) override {
        al_clear_to_color(al_map_rgb(20, 20, 20));

        float centroVentanaX = ANCHO_VENTANA / 2.0f;
        ALLEGRO_COLOR blanco = al_map_rgb(255, 255, 255);
        ALLEGRO_COLOR colorGrisClaro = al_map_rgb(200, 200, 200);

        al_draw_text(fuenteTexto, blanco, centroVentanaX, 35, ALLEGRO_ALIGN_CENTRE, "MODO INTELIGENTE (ALGORITMO A*)");

        if(!caminoSolucion.empty()){
            string textoPaso = "Paso: " + to_string(indicePasoActual) +  " / " + to_string((int)caminoSolucion.size() - 1);
            al_draw_text(fuenteTexto, colorGrisClaro, centroVentanaX, 70, ALLEGRO_ALIGN_CENTRE, textoPaso.c_str());
        }

        dibujarTablero(tableroActual, tableroX, tableroY, tamCelda, fuenteTexto);
        al_draw_text(fuenteTexto, colorGrisClaro, centroVentanaX, 445, ALLEGRO_ALIGN_CENTRE, mensajePantalla.c_str());

        mezclar.dibujar(fuenteTexto);
        resolver.dibujar(fuenteTexto);
        sigPaso.dibujar(fuenteTexto);
        menu.dibujar(fuenteTexto);
        b_heuristica.dibujar(fuenteTexto);
    }
};