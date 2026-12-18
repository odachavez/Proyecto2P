#ifndef OPERACIONES_ARBOL_H
#define OPERACIONES_ARBOL_H

#include <queue>
#include <stack>
#include "nodo.h"

// Declaraciones
Nodo* rotacionIzquierda(Nodo* x);
Nodo* rotacionDerecha(Nodo* x);

// Basicas
inline Nodo* nuevoNodo(int valor) {
    Nodo* nuevo = new Nodo;
    nuevo->dato = valor;
    nuevo->izquierdo = NULL;
    nuevo->derecho = NULL;
    return nuevo;
}

// Altura medida en aristas: vacio = -1; hoja = 0.
inline int altura(Nodo* raiz) {
    if (raiz == NULL)
        return -1;
    int izq = altura(raiz->izquierdo);
    int der = altura(raiz->derecho);
    if (izq > der)
        return izq + 1;
    return der + 1;
}

inline int contarNodos(Nodo* raiz) {
    if (raiz == NULL)
        return 0;
    return 1 + contarNodos(raiz->izquierdo) + contarNodos(raiz->derecho);
}

inline int factorEquilibrio(Nodo* raiz) {
    if (raiz == NULL)
        return 0;
    return altura(raiz->izquierdo) - altura(raiz->derecho);
}

inline bool tieneDosHijos(Nodo* n) {
    return n != NULL && n->izquierdo != NULL && n->derecho != NULL;
}

inline void liberar(Nodo* raiz) {
    if (raiz == NULL)
        return;
    liberar(raiz->izquierdo);
    liberar(raiz->derecho);
    delete raiz;
}

// Insercion (sin balancear). La raiz esta en el nivel 0.
inline Nodo* insertar(Nodo* raiz, int valor, int profundidadMaxima, ResultadoInsercion& res) {
    res.duplicado = false;
    res.excedeNiveles = false;
    res.camino.clear();

    if (raiz == NULL) {
        if (profundidadMaxima < 0) {
            res.excedeNiveles = true;
            return NULL;
        }
        res.camino.push_back(valor);
        return nuevoNodo(valor);
    }

    Nodo* actual = raiz;
    int profundidad = 0;
    while (true) {
        res.camino.push_back(actual->dato);
        if (valor == actual->dato) {
            res.duplicado = true;
            return raiz;
        }
        Nodo** siguiente = (valor < actual->dato) ? &actual->izquierdo : &actual->derecho;
        if (*siguiente == NULL) {
            if (profundidad + 1 > profundidadMaxima) {
                res.excedeNiveles = true;
                return raiz;
            }
            *siguiente = nuevoNodo(valor);
            res.camino.push_back(valor);
            return raiz;
        }
        actual = *siguiente;
        profundidad++;
    }
}

// Busqueda
inline Nodo* buscarNodo(Nodo* raiz, int valor) {
    while (raiz != NULL && raiz->dato != valor)
        raiz = (valor < raiz->dato) ? raiz->izquierdo : raiz->derecho;
    return raiz;
}

// Binaria: camino desde la raiz hasta la clave (o hasta el vacio)
inline vector<int> buscarBinaria(Nodo* raiz, int valor, bool& encontrado) {
    vector<int> camino;
    encontrado = false;
    Nodo* actual = raiz;
    while (actual != NULL) {
        camino.push_back(actual->dato);
        if (actual->dato == valor) {
            encontrado = true;
            break;
        }
        actual = (valor < actual->dato) ? actual->izquierdo : actual->derecho;
    }
    return camino;
}

// Recorridos
inline void preorden(Nodo* raiz, vector<int>& lista) {
    if (raiz == NULL)
        return;
    lista.push_back(raiz->dato);
    preorden(raiz->izquierdo, lista);
    preorden(raiz->derecho, lista);
}

inline void inorden(Nodo* raiz, vector<int>& lista) {
    if (raiz == NULL)
        return;
    inorden(raiz->izquierdo, lista);
    lista.push_back(raiz->dato);
    inorden(raiz->derecho, lista);
}

inline void postorden(Nodo* raiz, vector<int>& lista) {
    if (raiz == NULL)
        return;
    postorden(raiz->izquierdo, lista);
    postorden(raiz->derecho, lista);
    lista.push_back(raiz->dato);
}

// Anchura (BFS): por niveles, con una cola
inline vector<int> recorridoAnchura(Nodo* raiz) {
    vector<int> orden;
    if (raiz == NULL)
        return orden;
    queue<Nodo*> cola;
    cola.push(raiz);
    while (!cola.empty()) {
        Nodo* n = cola.front();
        cola.pop();
        orden.push_back(n->dato);
        if (n->izquierdo) cola.push(n->izquierdo);
        if (n->derecho) cola.push(n->derecho);
    }
    return orden;
}

// Profundidad (DFS): baja por una rama y retrocede, con una pila
inline vector<int> recorridoProfundidad(Nodo* raiz) {
    vector<int> orden;
    if (raiz == NULL)
        return orden;
    stack<Nodo*> pila;
    pila.push(raiz);
    while (!pila.empty()) {
        Nodo* n = pila.top();
        pila.pop();
        orden.push_back(n->dato);
        if (n->derecho) pila.push(n->derecho);
        if (n->izquierdo) pila.push(n->izquierdo);
    }
    return orden;
}

inline vector<int> cortarEn(const vector<int>& orden, int valor, bool& encontrado) {
    vector<int> corta;
    encontrado = false;
    for (size_t i = 0; i < orden.size(); i++) {
        corta.push_back(orden[i]);
        if (orden[i] == valor) {
            encontrado = true;
            break;
        }
    }
    return corta;
}

inline vector<int> buscarAnchura(Nodo* raiz, int valor, bool& encontrado) {
    return cortarEn(recorridoAnchura(raiz), valor, encontrado);
}

inline vector<int> buscarProfundidad(Nodo* raiz, int valor, bool& encontrado) {
    return cortarEn(recorridoProfundidad(raiz), valor, encontrado);
}

// Eliminacion (sin balancear): hoja, un hijo, dos hijos (sucesor o predecesor)
inline Nodo* eliminar(Nodo* raiz, int valor, bool usarPredecesor) {
    if (raiz == NULL)
        return NULL;

    if (valor < raiz->dato) {
        raiz->izquierdo = eliminar(raiz->izquierdo, valor, usarPredecesor);
        return raiz;
    }
    if (valor > raiz->dato) {
        raiz->derecho = eliminar(raiz->derecho, valor, usarPredecesor);
        return raiz;
    }

    if (raiz->izquierdo == NULL && raiz->derecho == NULL) {
        delete raiz;
        return NULL;
    }
    if (raiz->izquierdo == NULL) {
        Nodo* auxiliar = raiz->derecho;
        delete raiz;
        return auxiliar;
    }
    if (raiz->derecho == NULL) {
        Nodo* auxiliar = raiz->izquierdo;
        delete raiz;
        return auxiliar;
    }

    if (usarPredecesor) {
        Nodo* predecesor = raiz->izquierdo;
        while (predecesor->derecho != NULL)
            predecesor = predecesor->derecho;
        raiz->dato = predecesor->dato;
        raiz->izquierdo = eliminar(raiz->izquierdo, predecesor->dato, usarPredecesor);
    } else {
        Nodo* sucesor = raiz->derecho;
        while (sucesor->izquierdo != NULL)
            sucesor = sucesor->izquierdo;
        raiz->dato = sucesor->dato;
        raiz->derecho = eliminar(raiz->derecho, sucesor->dato, usarPredecesor);
    }
    return raiz;
}

// Rotaciones
inline Nodo* rotacionIzquierda(Nodo* x) {
    if (x == NULL || x->derecho == NULL)
        return x;
    Nodo* y = x->derecho;
    Nodo* temp = y->izquierdo;
    y->izquierdo = x;
    x->derecho = temp;
    return y;
}

inline Nodo* rotacionDerecha(Nodo* x) {
    if (x == NULL || x->izquierdo == NULL)
        return x;
    Nodo* y = x->izquierdo;
    Nodo* temp = y->derecho;
    y->derecho = x;
    x->izquierdo = temp;
    return y;
}

// Balanceo AVL: casos II, DD, ID, DI ("" si el nodo esta equilibrado)
inline string casoDesbalance(Nodo* n) {
    int fe = factorEquilibrio(n);
    if (fe > 1)
        return factorEquilibrio(n->izquierdo) >= 0 ? "II" : "ID";
    if (fe < -1)
        return factorEquilibrio(n->derecho) <= 0 ? "DD" : "DI";
    return "";
}

inline void listarDesbalanceados(Nodo* n, vector<Desbalance>& lista) {
    if (n == NULL)
        return;
    listarDesbalanceados(n->izquierdo, lista);
    string caso = casoDesbalance(n);
    if (!caso.empty()) {
        Desbalance d;
        d.clave = n->dato;
        d.fe = factorEquilibrio(n);
        d.caso = caso;
        lista.push_back(d);
    }
    listarDesbalanceados(n->derecho, lista);
}

// Primer nodo desbalanceado, empezando por los mas profundos
inline Nodo* primerDesbalanceado(Nodo* n) {
    if (n == NULL)
        return NULL;
    Nodo* r = primerDesbalanceado(n->izquierdo);
    if (r != NULL)
        return r;
    r = primerDesbalanceado(n->derecho);
    if (r != NULL)
        return r;
    return casoDesbalance(n).empty() ? NULL : n;
}

// Aplica UN giro (el del primer nodo desbalanceado) y devuelve la nueva raiz
inline Nodo* balancearUnPaso(Nodo* n, Giro& giro) {
    if (n == NULL || giro.hay)
        return n;
    n->izquierdo = balancearUnPaso(n->izquierdo, giro);
    if (giro.hay)
        return n;
    n->derecho = balancearUnPaso(n->derecho, giro);
    if (giro.hay)
        return n;

    string caso = casoDesbalance(n);
    if (caso.empty())
        return n;

    giro.hay = true;
    giro.caso = caso;
    giro.clave = n->dato;
    giro.fe = factorEquilibrio(n);

    if (caso == "II")
        return rotacionDerecha(n);
    if (caso == "DD")
        return rotacionIzquierda(n);
    if (caso == "ID") {
        n->izquierdo = rotacionIzquierda(n->izquierdo);
        return rotacionDerecha(n);
    }
    n->derecho = rotacionDerecha(n->derecho);
    return rotacionIzquierda(n);
}

#endif
