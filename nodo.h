#ifndef NODO_H
#define NODO_H

#include <string>
#include <vector>
using namespace std;

// Nodo del arbol binario
struct Nodo {
    int dato;
    Nodo* izquierdo;
    Nodo* derecho;
};

// Resultados de las operaciones
struct ResultadoInsercion {
    bool duplicado;
    bool excedeNiveles;
    vector<int> camino;
    ResultadoInsercion() : duplicado(false), excedeNiveles(false) {}
};

struct Giro {
    bool hay;
    string caso;
    int clave;
    int fe;
    Giro() : hay(false), clave(0), fe(0) {}
};

struct Desbalance {
    int clave;
    int fe;
    string caso;
};

#endif
