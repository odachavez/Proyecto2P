
#ifndef RESULTADOS_H
#define RESULTADOS_H

#include "listas.h"

// ==========================================
// RESULTADO GENERAL DE UNA OPERACION
// ==========================================

struct ResultadoOperacion {

    bool correcto;
    char mensaje[150];

    // Camino seguido durante la operacion
    Lista camino;

    // Nodos visitados
    Lista visitados;

    ResultadoOperacion() {
        correcto = false;
        mensaje[0] = '\0';
    }
};

// ==========================================
// INFORMACION DE UNA ROTACION
// ==========================================

struct PasoRotacion {

    char tipo[10];
    int nodo;

    PasoRotacion* siguiente;

    PasoRotacion(const char* nombre, int valor) {

        int i = 0;

        while (nombre[i] != '\0' && i < 9) {
            tipo[i] = nombre[i];
            i++;
        }

        tipo[i] = '\0';

        nodo = valor;
        siguiente = nullptr;
    }
};

// ==========================================
// RESULTADO DEL BALANCEO
// ==========================================

struct ResultadoBalanceo {

    bool huboRotaciones;

    PasoRotacion* primero;
    PasoRotacion* ultimo;

    ResultadoBalanceo() {
        huboRotaciones = false;
        primero = nullptr;
        ultimo = nullptr;
    }

    // Evitar copias de punteros dinamicos
    ResultadoBalanceo(const ResultadoBalanceo&) = delete;

    ResultadoBalanceo& operator=(
        const ResultadoBalanceo&
    ) = delete;

    // Registrar una rotacion
    void agregarPaso(const char* tipo, int valor) {

        PasoRotacion* nuevo =
            new PasoRotacion(tipo, valor);

        if (primero == nullptr) {
            primero = nuevo;
            ultimo = nuevo;
        }
        else {
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        }

        huboRotaciones = true;
    }

    // Liberar los pasos registrados
    void liberar() {

        PasoRotacion* actual = primero;

        while (actual != nullptr) {

            PasoRotacion* temporal = actual;

            actual = actual->siguiente;

            delete temporal;
        }

        primero = nullptr;
        ultimo = nullptr;

        huboRotaciones = false;
    }

    ~ResultadoBalanceo() {
        liberar();
    }
};

#endif
