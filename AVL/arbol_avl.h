
#ifndef ARBOL_AVL_H
#define ARBOL_AVL_H

#include "nodo.h"
#include "listas.h"
#include "resultados.h"
#include "estructuras_aux.h"

// Opciones de eliminacion
const int SUCESOR = 0;
const int PREDECESOR = 1;

// Opciones de busqueda
const int PROFUNDIDAD = 0;
const int ANCHURA = 1;

// Tipos de recorrido
const int PREORDEN = 0;
const int INORDEN = 1;
const int POSORDEN = 2;

class ArbolAVL {
private:

    Nodo* raiz;
    int nivelesMaximos;

    int obtenerAltura(Nodo* nodo);
    int calcularFactor(Nodo* nodo);

    Nodo* insertarNodo(
        Nodo* nodo, int valor, int nivel,
        ResultadoOperacion& resultado
    );

    Nodo* eliminarNodo(
        Nodo* nodo, int valor, int metodo,
        ResultadoOperacion& resultado
    );

    Nodo* obtenerMenor(Nodo* nodo);
    Nodo* obtenerMayor(Nodo* nodo);

    Nodo* rotacionIzquierda(Nodo* nodo);
    Nodo* rotacionDerecha(Nodo* nodo);

    Nodo* balancearNodo(
        Nodo* nodo,
        ResultadoBalanceo& resultado
    );

    void balancearNodoConPasos(
        Nodo*& nodo,
        bool& huboRotacion,
        void (*onAntesRotar)(const char* tipo, int pivote, void* userData),
        void* userData
    );

    void recorridoPreorden(Nodo* nodo, Lista& resultado);
    void recorridoInorden(Nodo* nodo, Lista& resultado);
    void recorridoPosorden(Nodo* nodo, Lista& resultado);

    void liberar(Nodo* nodo);

public:

    ArbolAVL();
    ~ArbolAVL();

    ArbolAVL(const ArbolAVL&) = delete;
    ArbolAVL& operator=(const ArbolAVL&) = delete;

    void establecerNivelesMaximos(int niveles);

    ResultadoOperacion insertar(int valor);
    ResultadoOperacion eliminar(int valor, int metodo);
    ResultadoOperacion buscar(int valor, int metodo);

    void balancear(ResultadoBalanceo& resultado);
    void balancearConPasos(
        void (*onAntesRotar)(const char* tipo, int pivote, void* userData),
        void* userData
    );

    void recorrer(int tipo, Lista& resultado);

    bool obtenerFactor(int valor, int& factor);
    bool estaVacio() const;
    bool estaBalanceado();

    Nodo* obtenerRaiz();
};

#endif
