#ifndef VALIDACION_H
#define VALIDACION_H

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include "nodo.h"
#include "operaciones_arbol.h"

const int CLAVE_MIN = -999;
const int CLAVE_MAX = 9999;
const int NIVELES_MIN = 2;
const int NIVELES_MAX = 7;

inline string enTexto(int v) {
    char b[32];
    sprintf(b, "%d", v);
    return string(b);
}

// Claves escritas por el usuario
inline bool validarClaves(const char* texto, vector<int>& claves, string& error) {
    claves.clear();
    const char* p = texto;
    while (*p) {
        while (*p && (isspace((unsigned char)*p) || *p == ',' || *p == ';'))
            ++p;
        if (!*p)
            break;
        const char* ini = p;
        while (*p && !isspace((unsigned char)*p) && *p != ',' && *p != ';')
            ++p;
        string token(ini, p);

        char* fin = NULL;
        long v = strtol(token.c_str(), &fin, 10);
        if (fin == token.c_str() || *fin != '\0' || v < CLAVE_MIN || v > CLAVE_MAX) {
            error = "'" + token + "' no es una clave valida. Use numeros enteros entre "
                    + enTexto(CLAVE_MIN) + " y " + enTexto(CLAVE_MAX) + ".";
            return false;
        }
        claves.push_back((int)v);
    }
    if (claves.empty()) {
        error = "Escriba una o varias claves enteras (separadas por espacios o comas).";
        return false;
    }
    return true;
}

inline bool validarUnaClave(const char* texto, int& valor, string& error) {
    vector<int> claves;
    if (!validarClaves(texto, claves, error))
        return false;
    if (claves.size() != 1) {
        error = "Escriba UNA sola clave entera entre " + enTexto(CLAVE_MIN) + " y " + enTexto(CLAVE_MAX) + ".";
        return false;
    }
    valor = claves[0];
    return true;
}

// Evitar duplicados
inline bool validarClaveNueva(Nodo* raiz, int valor, string& error) {
    if (buscarNodo(raiz, valor) != NULL) {
        error = "La clave " + enTexto(valor) + " ya existe: no se permiten duplicados.";
        return false;
    }
    return true;
}

inline bool validarArbolNoVacio(Nodo* raiz, string& error) {
    if (raiz == NULL) {
        error = "El arbol esta vacio.";
        return false;
    }
    return true;
}

// Limite de niveles: dentro del rango y no menor que los niveles ya ocupados
inline bool validarNiveles(int niveles, Nodo* raiz, string& error) {
    if (niveles < NIVELES_MIN || niveles > NIVELES_MAX) {
        error = "El limite debe estar entre " + enTexto(NIVELES_MIN) + " y " + enTexto(NIVELES_MAX) + " niveles.";
        return false;
    }
    int ocupados = altura(raiz) + 1;
    if (niveles < ocupados) {
        error = "El arbol ya ocupa " + enTexto(ocupados) + " niveles: el limite no puede ser menor.";
        return false;
    }
    return true;
}

#endif
