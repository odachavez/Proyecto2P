
#ifndef ESTRUCTURAS_AUX_H
#define ESTRUCTURAS_AUX_H

#include "nodo.h"

// Nodo para la cola y la pila
struct NodoAuxiliar {
    Nodo* dato;
    NodoAuxiliar* siguiente;

    NodoAuxiliar(Nodo* valor) {
        dato = valor;
        siguiente = nullptr;
    }
};

// Cola enlazada para BFS
class ColaNodos {
private:
    NodoAuxiliar* primero;
    NodoAuxiliar* ultimo;

public:
    ColaNodos() {
        primero = nullptr;
        ultimo = nullptr;
    }

    ~ColaNodos() {
        liberar();
    }

    bool estaVacia() const {
        return primero == nullptr;
    }

    void encolar(Nodo* valor) {
        NodoAuxiliar* nuevo = new NodoAuxiliar(valor);

        if (estaVacia()) {
            primero = nuevo;
            ultimo = nuevo;
        } else {
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        }
    }

    Nodo* desencolar() {
        if (estaVacia()) {
            return nullptr;
        }

        NodoAuxiliar* temporal = primero;
        Nodo* valor = temporal->dato;

        primero = primero->siguiente;

        if (primero == nullptr) {
            ultimo = nullptr;
        }

        delete temporal;
        return valor;
    }

    void liberar() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    ColaNodos(const ColaNodos&) = delete;
    ColaNodos& operator=(const ColaNodos&) = delete;
};

// Pila enlazada para DFS
class PilaNodos {
private:
    NodoAuxiliar* cima;

public:
    PilaNodos() {
        cima = nullptr;
    }

    ~PilaNodos() {
        liberar();
    }

    bool estaVacia() const {
        return cima == nullptr;
    }

    void apilar(Nodo* valor) {
        NodoAuxiliar* nuevo = new NodoAuxiliar(valor);

        nuevo->siguiente = cima;
        cima = nuevo;
    }

    Nodo* desapilar() {
        if (estaVacia()) {
            return nullptr;
        }

        NodoAuxiliar* temporal = cima;
        Nodo* valor = temporal->dato;

        cima = cima->siguiente;

        delete temporal;
        return valor;
    }

    void liberar() {
        while (!estaVacia()) {
            desapilar();
        }
    }
};

#endif
