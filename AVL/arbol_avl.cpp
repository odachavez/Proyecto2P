#include "arbol_avl.h"

// Copia un mensaje sin necesitar std::string.
void copiarMensaje(char destino[150], const char* origen) {
    int i = 0;

    while (origen[i] != '\0' && i < 149) {
        destino[i] = origen[i];
        i++;
    }

    destino[i] = '\0';
}

// Calcula la altura y comprueba el equilibrio de todo el arbol.
int alturaYVerificar(Nodo* nodo, bool& equilibrado) {
    if (nodo == nullptr) {
        return -1;
    }

    int alturaIzquierda =
        alturaYVerificar(nodo->izquierdo, equilibrado);

    int alturaDerecha =
        alturaYVerificar(nodo->derecho, equilibrado);

    int factor = alturaIzquierda - alturaDerecha;

    if (factor < -1 || factor > 1) {
        equilibrado = false;
    }

    if (alturaIzquierda > alturaDerecha) {
        return alturaIzquierda + 1;
    }

    return alturaDerecha + 1;
}


// CONSTRUCTOR Y DESTRUCTOR

ArbolAVL::ArbolAVL() {
    raiz = nullptr;
    nivelesMaximos = 10;
}

ArbolAVL::~ArbolAVL() {
    liberar(raiz);
    raiz = nullptr;
}


// ALTURA Y FACTOR DE EQUILIBRIO

int ArbolAVL::obtenerAltura(Nodo* nodo) {
    if (nodo == nullptr) {
        return -1;
    }

    int izquierda = obtenerAltura(nodo->izquierdo);
    int derecha = obtenerAltura(nodo->derecho);

    if (izquierda > derecha) {
        return izquierda + 1;
    }

    return derecha + 1;
}

int ArbolAVL::calcularFactor(Nodo* nodo) {
    if (nodo == nullptr) {
        return 0;
    }

    return obtenerAltura(nodo->izquierdo)
         - obtenerAltura(nodo->derecho);
}


// CONFIGURACION DE NIVELES

void ArbolAVL::establecerNivelesMaximos(int niveles) {
    if (niveles < 1) {
        nivelesMaximos = 1;
    } else {
        nivelesMaximos = niveles;
    }
}


// ESTADO DEL ARBOL

bool ArbolAVL::estaVacio() const {
    return raiz == nullptr;
}

Nodo* ArbolAVL::obtenerRaiz() {
    return raiz;
}

bool ArbolAVL::obtenerFactor(int valor, int& factor) {
    Nodo* actual = raiz;

    while (actual != nullptr) {
        if (valor == actual->dato) {
            factor = calcularFactor(actual);
            return true;
        }

        if (valor < actual->dato) {
            actual = actual->izquierdo;
        } else {
            actual = actual->derecho;
        }
    }

    return false;
}

bool ArbolAVL::estaBalanceado() {
    bool equilibrado = true;

    alturaYVerificar(raiz, equilibrado);

    return equilibrado;
}

// INSERCION

Nodo* ArbolAVL::insertarNodo(
    Nodo* nodo,
    int valor,
    int nivel,
    ResultadoOperacion& resultado
) {
    if (nodo == nullptr) {
        if (nivel >= nivelesMaximos) {
            resultado.correcto = false;
            copiarMensaje(
                resultado.mensaje,
                "Se alcanzo el limite maximo de niveles."
            );

            return nullptr;
        }

        Nodo* nuevo = new Nodo(valor);

        nuevo->dato = valor;
        nuevo->izquierdo = nullptr;
        nuevo->derecho = nullptr;

        resultado.correcto = true;

        return nuevo;
    }

    resultado.camino.insertarFinal(nodo->dato);
    resultado.visitados.insertarFinal(nodo->dato);

    if (valor == nodo->dato) {
        resultado.correcto = false;

        copiarMensaje(
            resultado.mensaje,
            "El valor ya existe en el arbol."
        );

        return nodo;
    }

    if (valor < nodo->dato) {
        nodo->izquierdo = insertarNodo(
            nodo->izquierdo,
            valor,
            nivel + 1,
            resultado
        );
    } else {
        nodo->derecho = insertarNodo(
            nodo->derecho,
            valor,
            nivel + 1,
            resultado
        );
    }

    return nodo;
}

ResultadoOperacion ArbolAVL::insertar(int valor) {
    ResultadoOperacion resultado;

    raiz = insertarNodo(
        raiz,
        valor,
        0,
        resultado
    );

    if (resultado.correcto) {
        copiarMensaje(
            resultado.mensaje,
            "Valor insertado correctamente. El arbol no se ha balanceado."
        );
    }

    return resultado;
}


// OBTENER MENOR Y MAYOR

Nodo* ArbolAVL::obtenerMenor(Nodo* nodo) {
    if (nodo == nullptr) {
        return nullptr;
    }

    while (nodo->izquierdo != nullptr) {
        nodo = nodo->izquierdo;
    }

    return nodo;
}

Nodo* ArbolAVL::obtenerMayor(Nodo* nodo) {
    if (nodo == nullptr) {
        return nullptr;
    }

    while (nodo->derecho != nullptr) {
        nodo = nodo->derecho;
    }

    return nodo;
}

// ELIMINACION

Nodo* ArbolAVL::eliminarNodo(
    Nodo* nodo,
    int valor,
    int metodo,
    ResultadoOperacion& resultado
) {
    if (nodo == nullptr) {
        return nullptr;
    }

    resultado.camino.insertarFinal(nodo->dato);
    resultado.visitados.insertarFinal(nodo->dato);

    if (valor < nodo->dato) {
        nodo->izquierdo = eliminarNodo(
            nodo->izquierdo,
            valor,
            metodo,
            resultado
        );

        return nodo;
    }

    if (valor > nodo->dato) {
        nodo->derecho = eliminarNodo(
            nodo->derecho,
            valor,
            metodo,
            resultado
        );

        return nodo;
    }

    // El nodo que se quiere eliminar fue encontrado.
    resultado.correcto = true;

    // Caso 1: no tiene hijos.
    if (nodo->izquierdo == nullptr &&
        nodo->derecho == nullptr) {

        delete nodo;
        return nullptr;
    }

    // Caso 2: solamente tiene hijo derecho.
    if (nodo->izquierdo == nullptr) {
        Nodo* temporal = nodo->derecho;

        delete nodo;
        return temporal;
    }

    // Caso 3: solamente tiene hijo izquierdo.
    if (nodo->derecho == nullptr) {
        Nodo* temporal = nodo->izquierdo;

        delete nodo;
        return temporal;
    }

    // Caso 4: tiene dos hijos.
    if (metodo == SUCESOR) {
        // Menor valor del subarbol derecho.
        Nodo* reemplazo = obtenerMenor(nodo->derecho);

        nodo->dato = reemplazo->dato;

        nodo->derecho = eliminarNodo(
            nodo->derecho,
            reemplazo->dato,
            metodo,
            resultado
        );
    } else {
        // Mayor valor del subarbol izquierdo.
        Nodo* reemplazo = obtenerMayor(nodo->izquierdo);

        nodo->dato = reemplazo->dato;

        nodo->izquierdo = eliminarNodo(
            nodo->izquierdo,
            reemplazo->dato,
            metodo,
            resultado
        );
    }

    return nodo;
}

ResultadoOperacion ArbolAVL::eliminar(int valor, int metodo) {
    ResultadoOperacion resultado;

    if (metodo != SUCESOR && metodo != PREDECESOR) {
        copiarMensaje(
            resultado.mensaje,
            "El metodo de eliminacion no es valido."
        );

        return resultado;
    }

    raiz = eliminarNodo(
        raiz,
        valor,
        metodo,
        resultado
    );

    if (resultado.correcto) {
        copiarMensaje(
            resultado.mensaje,
            "Nodo eliminado correctamente. El arbol no se ha balanceado."
        );
    } else {
        copiarMensaje(
            resultado.mensaje,
            "El valor no existe en el arbol."
        );
    }

    return resultado;
}


// BUSQUEDA

ResultadoOperacion ArbolAVL::buscar(int valor, int metodo) {
    ResultadoOperacion resultado;

    if (metodo != PROFUNDIDAD && metodo != ANCHURA) {
        copiarMensaje(
            resultado.mensaje,
            "El metodo de busqueda no es valido."
        );

        return resultado;
    }

    if (raiz == nullptr) {
        copiarMensaje(
            resultado.mensaje,
            "El arbol esta vacio."
        );

        return resultado;
    }

    bool encontrado = false;

    if (metodo == ANCHURA) {
        // BUSQUEDA POR ANCHURA: BFS
        ColaNodos cola;

        cola.encolar(raiz);

        while (!cola.estaVacia()) {
            Nodo* actual = cola.desencolar();

            resultado.visitados.insertarFinal(actual->dato);

            if (actual->dato == valor) {
                encontrado = true;
                break;
            }

            if (actual->izquierdo != nullptr) {
                cola.encolar(actual->izquierdo);
            }

            if (actual->derecho != nullptr) {
                cola.encolar(actual->derecho);
            }
        }
    } else {
        // BUSQUEDA POR PROFUNDIDAD: DFS
        PilaNodos pila;

        pila.apilar(raiz);

        while (!pila.estaVacia()) {
            Nodo* actual = pila.desapilar();

            resultado.visitados.insertarFinal(actual->dato);

            if (actual->dato == valor) {
                encontrado = true;
                break;
            }

            // Se apila primero el derecho para visitar
            // primero el izquierdo.
            if (actual->derecho != nullptr) {
                pila.apilar(actual->derecho);
            }

            if (actual->izquierdo != nullptr) {
                pila.apilar(actual->izquierdo);
            }
        }
    }

    if (encontrado) {
        resultado.correcto = true;

        // Se reconstruye el camino desde la raiz
        // hasta el valor encontrado.
        Nodo* actual = raiz;

        while (actual != nullptr) {
            resultado.camino.insertarFinal(actual->dato);

            if (actual->dato == valor) {
                break;
            }

            if (valor < actual->dato) {
                actual = actual->izquierdo;
            } else {
                actual = actual->derecho;
            }
        }

        copiarMensaje(
            resultado.mensaje,
            "Valor encontrado correctamente."
        );
    } else {
        resultado.correcto = false;

        copiarMensaje(
            resultado.mensaje,
            "El valor no se encuentra en el arbol."
        );
    }

    return resultado;
}


// ROTACIONES

Nodo* ArbolAVL::rotacionDerecha(Nodo* nodo) {
    Nodo* nuevaRaiz = nodo->izquierdo;
    Nodo* temporal = nuevaRaiz->derecho;

    nuevaRaiz->derecho = nodo;
    nodo->izquierdo = temporal;

    return nuevaRaiz;
}

Nodo* ArbolAVL::rotacionIzquierda(Nodo* nodo) {
    Nodo* nuevaRaiz = nodo->derecho;
    Nodo* temporal = nuevaRaiz->izquierdo;

    nuevaRaiz->izquierdo = nodo;
    nodo->derecho = temporal;

    return nuevaRaiz;
}


// BALANCEO DE UN NODO Y SUS SUBARBOLES

Nodo* ArbolAVL::balancearNodo(
    Nodo* nodo,
    ResultadoBalanceo& resultado
) {
    if (nodo == nullptr) {
        return nullptr;
    }

    // Primero se procesan los subarboles.
    nodo->izquierdo = balancearNodo(
        nodo->izquierdo,
        resultado
    );

    nodo->derecho = balancearNodo(
        nodo->derecho,
        resultado
    );

    int factor = calcularFactor(nodo);

    // Desbalance hacia la izquierda.
    if (factor > 1) {
        int factorHijo = calcularFactor(nodo->izquierdo);

        // Caso izquierda-izquierda.
        if (factorHijo >= 0) {
            resultado.agregarPaso(
                "Derecha",
                nodo->dato
            );

            nodo = rotacionDerecha(nodo);
        } else {
            // Caso izquierda-derecha.
            resultado.agregarPaso(
                "Izquierda",
                nodo->izquierdo->dato
            );

            nodo->izquierdo = rotacionIzquierda(
                nodo->izquierdo
            );

            resultado.agregarPaso(
                "Derecha",
                nodo->dato
            );

            nodo = rotacionDerecha(nodo);
        }
    }

    // Desbalance hacia la derecha.
    else if (factor < -1) {
        int factorHijo = calcularFactor(nodo->derecho);

        // Caso derecha-derecha.
        if (factorHijo <= 0) {
            resultado.agregarPaso(
                "Izquierda",
                nodo->dato
            );

            nodo = rotacionIzquierda(nodo);
        } else {
            // Caso derecha-izquierda.
            resultado.agregarPaso(
                "Derecha",
                nodo->derecho->dato
            );

            nodo->derecho = rotacionDerecha(
                nodo->derecho
            );

            resultado.agregarPaso(
                "Izquierda",
                nodo->dato
            );

            nodo = rotacionIzquierda(nodo);
        }
    }

    return nodo;
}

void ArbolAVL::balancearNodoConPasos(
    Nodo*& nodo,
    bool& huboRotacion,
    void (*onAntesRotar)(const char* tipo, int pivote, void* userData),
    void* userData
) {
    if (nodo == nullptr) {
        return;
    }

    balancearNodoConPasos(nodo->izquierdo, huboRotacion, onAntesRotar, userData);
    balancearNodoConPasos(nodo->derecho, huboRotacion, onAntesRotar, userData);

    int factor = calcularFactor(nodo);

    if (factor > 1) {
        int factorHijo = calcularFactor(nodo->izquierdo);

        if (factorHijo >= 0) {
            if (onAntesRotar) onAntesRotar("Rotación Simple Derecha: Giro a la derecha", nodo->dato, userData);
            nodo = rotacionDerecha(nodo);
            huboRotacion = true;
        } else {
            if (onAntesRotar) onAntesRotar("Rotación Doble Izq-Der (1/2): Giro a la izquierda", nodo->izquierdo->dato, userData);
            nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
            if (onAntesRotar) onAntesRotar("Rotación Doble Izq-Der (2/2): Giro a la derecha", nodo->dato, userData);
            nodo = rotacionDerecha(nodo);
            huboRotacion = true;
        }
    } else if (factor < -1) {
        int factorHijo = calcularFactor(nodo->derecho);

        if (factorHijo <= 0) {
            if (onAntesRotar) onAntesRotar("Rotación Simple Izquierda: Giro a la izquierda", nodo->dato, userData);
            nodo = rotacionIzquierda(nodo);
            huboRotacion = true;
        } else {
            if (onAntesRotar) onAntesRotar("Rotación Doble Der-Izq (1/2): Giro a la derecha", nodo->derecho->dato, userData);
            nodo->derecho = rotacionDerecha(nodo->derecho);
            if (onAntesRotar) onAntesRotar("Rotación Doble Der-Izq (2/2): Giro a la izquierda", nodo->dato, userData);
            nodo = rotacionIzquierda(nodo);
            huboRotacion = true;
        }
    }
}

void ArbolAVL::balancearConPasos(
    void (*onAntesRotar)(const char* tipo, int pivote, void* userData),
    void* userData
) {
    for (int iter = 0; iter < 128; ++iter) {
        bool huboRotacion = false;
        balancearNodoConPasos(raiz, huboRotacion, onAntesRotar, userData);
        if (!huboRotacion) {
            break;
        }
    }
}


// BALANCEAR TODO EL ARBOL

void ArbolAVL::balancear(ResultadoBalanceo& resultado) {
    // Se eliminan los pasos de un balanceo anterior.
    resultado.liberar();

    // Se realizan pasadas hasta que ninguna rotacion sea necesaria.
    while (true) {
        PasoRotacion* ultimoAnterior = resultado.ultimo;

        raiz = balancearNodo(
            raiz,
            resultado
        );

        // Si no se agregaron pasos, ya no hubo rotaciones.
        if (resultado.ultimo == ultimoAnterior) {
            break;
        }
    }
}


// RECORRIDOS

void ArbolAVL::recorridoPreorden(
    Nodo* nodo,
    Lista& resultado
) {
    if (nodo == nullptr) {
        return;
    }

    resultado.insertarFinal(nodo->dato);

    recorridoPreorden(nodo->izquierdo, resultado);
    recorridoPreorden(nodo->derecho, resultado);
}

void ArbolAVL::recorridoInorden(
    Nodo* nodo,
    Lista& resultado
) {
    if (nodo == nullptr) {
        return;
    }

    recorridoInorden(nodo->izquierdo, resultado);

    resultado.insertarFinal(nodo->dato);

    recorridoInorden(nodo->derecho, resultado);
}

void ArbolAVL::recorridoPosorden(
    Nodo* nodo,
    Lista& resultado
) {
    if (nodo == nullptr) {
        return;
    }

    recorridoPosorden(nodo->izquierdo, resultado);
    recorridoPosorden(nodo->derecho, resultado);

    resultado.insertarFinal(nodo->dato);
}

void ArbolAVL::recorrer(int tipo, Lista& resultado) {
    resultado.liberar();

    if (tipo == PREORDEN) {
        recorridoPreorden(raiz, resultado);
    } else if (tipo == INORDEN) {
        recorridoInorden(raiz, resultado);
    } else if (tipo == POSORDEN) {
        recorridoPosorden(raiz, resultado);
    }
}


// LIBERAR MEMORIA DEL ARBOL

void ArbolAVL::liberar(Nodo* nodo) {
    if (nodo == nullptr) {
        return;
    }

    liberar(nodo->izquierdo);
    liberar(nodo->derecho);

    delete nodo;
}
