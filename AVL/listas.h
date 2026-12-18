#ifndef LISTAS_H
#define LISTAS_H

#include <iostream>

struct NodoLista {
    int dato;
    NodoLista* siguiente;
};

class Lista {
private:
    NodoLista* primero;
    NodoLista* ultimo;

public:
    Lista() {
        primero = nullptr;
        ultimo = nullptr;
    }

    // Constructor de copia: crea una lista independiente
    Lista(const Lista& otra) {
        primero = nullptr;
        ultimo = nullptr;

        NodoLista* actual = otra.primero;

        while (actual != nullptr) {
            insertarFinal(actual->dato);
            actual = actual->siguiente;
        }
    }

    // Operador de asignacion: copia todos los elementos
    Lista& operator=(const Lista& otra) {
        if (this != &otra) {
            liberar();

            NodoLista* actual = otra.primero;

            while (actual != nullptr) {
                insertarFinal(actual->dato);
                actual = actual->siguiente;
            }
        }

        return *this;
    }

    ~Lista() {
        liberar();
    }

    bool estaVacia() const {
        return primero == nullptr;
    }

    void insertarFinal(int valor) {
        NodoLista* nuevo = new NodoLista;

        nuevo->dato = valor;
        nuevo->siguiente = nullptr;

        if (estaVacia()) {
            primero = nuevo;
            ultimo = nuevo;
        } else {
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        }
    }

    int longitud() const {
        int cantidad = 0;
        NodoLista* actual = primero;

        while (actual != nullptr) {
            cantidad++;
            actual = actual->siguiente;
        }

        return cantidad;
    }

    bool obtener(int indice, int& valor) const {
        if (indice < 0) {
            return false;
        }

        NodoLista* actual = primero;
        int posicion = 0;

        while (actual != nullptr) {
            if (posicion == indice) {
                valor = actual->dato;
                return true;
            }

            actual = actual->siguiente;
            posicion++;
        }

        return false;
    }

    void mostrar() const {
        NodoLista* actual = primero;

        while (actual != nullptr) {
            std::cout << actual->dato << " ";
            actual = actual->siguiente;
        }

        std::cout << std::endl;
    }

    void liberar() {
        NodoLista* actual = primero;

        while (actual != nullptr) {
            NodoLista* temporal = actual;
            actual = actual->siguiente;
            delete temporal;
        }

        primero = nullptr;
        ultimo = nullptr;
    }
};

#endif