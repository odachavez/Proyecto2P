#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "interfaz_avl.h"
#include "arbol_avl.h"
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <GL/gl.h>

// ---------------------------------------------------------------------------
// Estructuras de animacion y snapshots
// ---------------------------------------------------------------------------

struct SnapNode {
    int dato;
    int fe;
    int nivel;
    int izq; // indice en el vector (-1 si null)
    int der; // indice en el vector (-1 si null)
};

struct BalanceoSnapshot {
    std::vector<SnapNode> nodos;
    int raizIdx = -1;
    std::string rotTipo;    // "Derecha" o "Izquierda" (vacio en el paso final)
    int rotNodo = 0;        // valor del nodo pivote
    int rotFactor = 0;      // FE del pivote antes de rotar
    std::string descripcion;
};

struct AnimNodeState {
    float x = 0.0f;
    float y = 0.0f;
    float r = 22.0f;
    bool initialized = false;
};

enum OperacionAnim {
    ANIM_NINGUNA = 0,
    ANIM_INSERTAR,
    ANIM_BUSCAR,
    ANIM_ELIMINAR,
    ANIM_RECORRIDO
};

// ---------------------------------------------------------------------------
// Estado global de la aplicacion
// ---------------------------------------------------------------------------

static ArbolAVL arbol;
static int valorUno = 50;
static char entradaVarios[512] = "";
static char claveTexto[64] = "";
static bool modoUno = true;

static int maxNiveles = 7;
static int metodoBusqueda = ANCHURA;
static int metodoEliminacion = SUCESOR;
static int tipoRecorrido = PREORDEN;
static float velocidad = 1.0f;

static bool mostrarFactores = false;
static bool verHistorial = false;
static bool abrirPopupDesbalance = false;
static bool abrirPopupAyuda = false;

// Notificacion tipo toast en la esquina inferior derecha del arbol
static bool notifVisible = false;
static std::string notifTitulo = "";
static std::string notifMensaje = "";
static float notifTimer = 0.0f;
static ImFont* gBoldFont = nullptr;

static std::string estado = "Listo para trabajar con el árbol AVL.";
static std::vector<std::string> historial;

// Recorrido / camino mostrado abajo
static std::vector<int> recorridoActual;
static std::string tituloRecorrido = "Recorrido / camino";

// Animacion fluida de posiciones de nodos (clave = valor del nodo)
static std::unordered_map<int, AnimNodeState> animNodos;

// Animacion paso a paso de balanceo (con snapshots)
static std::vector<BalanceoSnapshot> pasosBalanceo;
static int pasoBalanceoActual = 0;
static bool animandoBalanceo = false;
static bool balanceoPausado = false;
static float timerBalanceo = 0.0f;

// Animacion de busqueda, eliminacion y recorridos
static OperacionAnim opAnim = ANIM_NINGUNA;
static std::vector<int> animSecuencia; // nodos visitados paso a paso
static std::vector<int> animCamino;    // camino raiz -> objetivo
static int animIndice = 0;
static float animTimer = 0.0f;
static float animHoldTimer = 0.0f;
static bool animEnPausaFinal = false;
static bool animEncontrado = false;
static int animObjetivo = 0;
static int animMetodoElim = SUCESOR;
static bool animEsperandoBorrado = false;
static int nodoRecienInsertado = 0;
static float timerRecienInsertado = 0.0f;

// Cola y estado de animacion de insercion uno por uno
static std::vector<int> colaInsercion;
static bool insEsperandoEnlace = false;
static float insFloatX = 0.0f;
static float insFloatY = 0.0f;
static bool insFloatInit = false;
static bool insEnArbolVacio = false;

// ---------------------------------------------------------------------------
// Utilidades
// ---------------------------------------------------------------------------

static bool contiene(const std::vector<int>& v, int x) {
    return std::find(v.begin(), v.end(), x) != v.end();
}

static void registrar(const std::string& s) {
    historial.insert(historial.begin(), s);
    if (historial.size() > 80) historial.pop_back();
    estado = s;
}

static void mostrarNotificacion(const std::string& titulo, const std::string& msg) {
    notifTitulo = titulo;
    notifMensaje = msg;
    notifVisible = true;
    notifTimer = 7.0f;
}

static std::vector<int> listaVector(const Lista& l) {
    std::vector<int> v;
    for (int i = 0, x = 0; i < l.longitud(); ++i) {
        if (l.obtener(i, x)) v.push_back(x);
    }
    return v;
}

static bool leerEnteros(const char* texto, std::vector<int>& valores) {
    valores.clear();
    std::string s(texto);
    for (char& c : s) {
        if (c == ',' || c == ';') c = ' ';
    }
    std::stringstream ss(s);
    int x = 0;
    while (ss >> x) valores.push_back(x);
    ss.clear();
    std::string extra;
    if (ss >> extra) return false;
    return !valores.empty();
}

static int contarNodos(Nodo* n) {
    return n ? 1 + contarNodos(n->izquierdo) + contarNodos(n->derecho) : 0;
}

static int alturaArbol(Nodo* n) {
    return n ? 1 + std::max(alturaArbol(n->izquierdo), alturaArbol(n->derecho)) : 0;
}

static int contarDesbalanceados(Nodo* n) {
    if (!n) return 0;
    int fe = 0;
    arbol.obtenerFactor(n->dato, fe);
    int c = (fe < -1 || fe > 1) ? 1 : 0;
    return c + contarDesbalanceados(n->izquierdo) + contarDesbalanceados(n->derecho);
}

static int capturarSnapshotRec(Nodo* n, int nivel, std::vector<SnapNode>& out) {
    if (!n) return -1;
    int idx = (int)out.size();
    int fe = 0;
    arbol.obtenerFactor(n->dato, fe);
    out.push_back({n->dato, fe, nivel, -1, -1});
    int izqIdx = capturarSnapshotRec(n->izquierdo, nivel + 1, out);
    int derIdx = capturarSnapshotRec(n->derecho, nivel + 1, out);
    out[idx].izq = izqIdx;
    out[idx].der = derIdx;
    return idx;
}

static BalanceoSnapshot capturarSnapshot() {
    BalanceoSnapshot snap;
    snap.raizIdx = capturarSnapshotRec(arbol.obtenerRaiz(), 0, snap.nodos);
    return snap;
}

static void verificarDesbalanceYNotificar() {
    if (!arbol.estaVacio() && !arbol.estaBalanceado()) {
        mostrarFactores = true;
        abrirPopupDesbalance = true;
        registrar("Árbol desbalanceado: factores de equilibrio activados.");
    }
}

static void limpiarTodo() {
    arbol.~ArbolAVL();
    new (&arbol) ArbolAVL();
    arbol.establecerNivelesMaximos(maxNiveles);
    animNodos.clear();
    pasosBalanceo.clear();
    animandoBalanceo = false;
    balanceoPausado = false;
    opAnim = ANIM_NINGUNA;
    animSecuencia.clear();
    animCamino.clear();
    recorridoActual.clear();
    mostrarFactores = false;
    timerRecienInsertado = 0.0f;
    colaInsercion.clear();
    insEsperandoEnlace = false;
    insFloatInit = false;
    tituloRecorrido = "Recorrido / camino";
    registrar("Árbol limpiado correctamente.");
}

// ---------------------------------------------------------------------------
// Operaciones con animacion
// ---------------------------------------------------------------------------

static bool simularCaminoInsercion(Nodo* raiz, int v, int maxNiv, std::vector<int>& pathOut, std::string& errorOut) {
    pathOut.clear();
    errorOut.clear();
    Nodo* cur = raiz;
    int nivel = 0;
    while (cur != nullptr) {
        pathOut.push_back(cur->dato);
        if (v == cur->dato) {
            errorOut = "El valor ya existe en el árbol.";
            return false;
        }
        cur = (v < cur->dato) ? cur->izquierdo : cur->derecho;
        ++nivel;
    }
    if (nivel >= maxNiv) {
        errorOut = "Se alcanzó el límite máximo de niveles.";
        return false;
    }
    return true;
}

static void iniciarSiguienteInsercion() {
    while (!colaInsercion.empty()) {
        int v = colaInsercion.front();
        colaInsercion.erase(colaInsercion.begin());

        std::vector<int> path;
        std::string err;
        if (!simularCaminoInsercion(arbol.obtenerRaiz(), v, maxNiveles, path, err)) {
            std::string msg = "No se puede ingresar " + std::to_string(v) + ": " + err;
            registrar(msg);
            mostrarNotificacion("No se pudo insertar", msg);
            continue;
        }

        opAnim = ANIM_INSERTAR;
        animObjetivo = v;
        animSecuencia = path;
        animCamino = path;
        animIndice = 0;
        animTimer = 0.0f;
        animHoldTimer = 0.0f;
        animEnPausaFinal = false;
        insEsperandoEnlace = true;
        insFloatInit = false;
        insEnArbolVacio = path.empty();

        recorridoActual = path;
        tituloRecorrido = "Insertando " + std::to_string(v);
        registrar("Buscando posición para insertar " + std::to_string(v) + "...");
        return;
    }
}

static void procesarInsercion() {
    if (animandoBalanceo) {
        registrar("Finalice el balanceo paso a paso antes de insertar.");
        return;
    }

    std::vector<int> vals;
    if (modoUno) {
        vals.push_back(valorUno);
    } else {
        if (!leerEnteros(entradaVarios, vals)) {
            registrar("Ingrese uno o varios enteros separados por coma o espacio.");
            return;
        }
        entradaVarios[0] = '\0';
    }

    for (int v : vals) {
        colaInsercion.push_back(v);
    }

    if (opAnim != ANIM_INSERTAR) {
        opAnim = ANIM_NINGUNA;
        iniciarSiguienteInsercion();
    }
}

static void onPasoRotacionCallback(const char* tipo, int pivote, void*) {
    BalanceoSnapshot snap = capturarSnapshot();
    int fe = 0;
    for (const auto& sn : snap.nodos) {
        if (sn.dato == pivote) {
            fe = sn.fe;
            break;
        }
    }
    snap.rotTipo = tipo;
    snap.rotNodo = pivote;
    snap.rotFactor = fe;
    pasosBalanceo.push_back(snap);
}

static void iniciarBalanceo() {
    if (arbol.estaVacio()) {
        registrar("No hay nodos para balancear.");
        return;
    }
    if (arbol.estaBalanceado()) {
        registrar("El árbol ya está equilibrado.");
        return;
    }

    opAnim = ANIM_NINGUNA;
    pasosBalanceo.clear();

    // Capturar todos los estados previos a cada rotacion usando balancearConPasos
    arbol.balancearConPasos(onPasoRotacionCallback, nullptr);

    // Capturar el estado final ya equilibrado
    BalanceoSnapshot finalSnap = capturarSnapshot();
    finalSnap.rotTipo = "";
    finalSnap.rotNodo = 0;
    finalSnap.rotFactor = 0;
    finalSnap.descripcion = "Árbol AVL balanceado correctamente.";
    pasosBalanceo.push_back(finalSnap);

    int totalRot = (int)pasosBalanceo.size() - 1;
    for (int i = 0; i < totalRot; ++i) {
        pasosBalanceo[i].descripcion =
            "Paso " + std::to_string(i + 1) + " / " + std::to_string(totalRot) +
            ": " + pasosBalanceo[i].rotTipo + " (Nodo " +
            std::to_string(pasosBalanceo[i].rotNodo) +
            ", FE = " + std::to_string(pasosBalanceo[i].rotFactor) + ")";
    }

    pasoBalanceoActual = 0;
    timerBalanceo = 0.0f;
    animandoBalanceo = true;
    balanceoPausado = false;
    mostrarFactores = true;
    registrar("Balanceo paso a paso iniciado (" + std::to_string(totalRot) + " rotación(es)).");
}

static void iniciarBusqueda() {
    if (animandoBalanceo) {
        registrar("Finalice el balanceo antes de buscar.");
        return;
    }
    if (arbol.estaVacio()) {
        registrar("El árbol está vacío.");
        mostrarNotificacion("Árbol vacío", "No hay nodos en el árbol para buscar.");
        return;
    }
    int v = std::atoi(claveTexto);
    ResultadoOperacion r = arbol.buscar(v, metodoBusqueda);
    animSecuencia = listaVector(r.visitados);
    animCamino = listaVector(r.camino);
    animEncontrado = r.correcto;
    animObjetivo = v;
    animIndice = 0;
    animTimer = 0.0f;
    animHoldTimer = 0.0f;
    animEnPausaFinal = false;
    animEsperandoBorrado = false;
    opAnim = ANIM_BUSCAR;

    recorridoActual = animSecuencia;
    tituloRecorrido = (metodoBusqueda == ANCHURA) ? "Búsqueda BFS (visitados)" : "Búsqueda DFS (visitados)";
    registrar(r.mensaje);
}

static void iniciarEliminacion() {
    if (animandoBalanceo) {
        registrar("Finalice el balanceo antes de eliminar.");
        return;
    }
    if (arbol.estaVacio()) {
        registrar("El árbol está vacío.");
        mostrarNotificacion("Árbol vacío", "No hay nodos en el árbol para eliminar.");
        return;
    }
    int v = std::atoi(claveTexto);
    // Primero buscamos para obtener el camino y animar el resaltado rojo antes de borrar
    ResultadoOperacion busq = arbol.buscar(v, PROFUNDIDAD);
    if (!busq.correcto) {
        std::string msg = "No se puede eliminar: la clave " + std::to_string(v) + " no existe en el árbol.";
        registrar(msg);
        mostrarNotificacion("Clave no encontrada", msg);
        opAnim = ANIM_NINGUNA;
        recorridoActual.clear();
        return;
    }

    animSecuencia = listaVector(busq.camino);
    animCamino = animSecuencia;
    animEncontrado = true;
    animObjetivo = v;
    animMetodoElim = metodoEliminacion;
    animIndice = 0;
    animTimer = 0.0f;
    animHoldTimer = 0.0f;
    animEnPausaFinal = false;
    animEsperandoBorrado = true;
    opAnim = ANIM_ELIMINAR;

    recorridoActual = animCamino;
    tituloRecorrido = "Camino de eliminación";
    registrar("Localizando nodo " + std::to_string(v) + " para eliminar...");
}

static void iniciarRecorrido() {
    if (animandoBalanceo) {
        registrar("Finalice el balanceo antes de recorrer.");
        return;
    }
    if (arbol.estaVacio()) {
        registrar("El arbol esta vacio.");
        return;
    }
    Lista l;
    arbol.recorrer(tipoRecorrido, l);
    animSecuencia = listaVector(l);
    animCamino.clear();
    animEncontrado = true;
    animIndice = 0;
    animTimer = 0.0f;
    animHoldTimer = 0.0f;
    animEnPausaFinal = false;
    animEsperandoBorrado = false;
    opAnim = ANIM_RECORRIDO;

    const char* rs[] = {"Preorden", "Inorden", "Posorden"};
    recorridoActual = animSecuencia;
    tituloRecorrido = rs[tipoRecorrido];
    registrar(std::string("Recorrido ") + rs[tipoRecorrido] + " iniciado.");
}

// ---------------------------------------------------------------------------
// Dibujo de flecha curva para rotaciones (estilo Imagen 2)
// ---------------------------------------------------------------------------

static void dibujarFlechaRotacion(
    ImDrawList* dl, ImVec2 centro, float r, bool derecha, const char* etiqueta,
    float canvasLeft, float canvasRight, float canvasTop
) {
    ImU32 col = IM_COL32(220, 48, 56, 255);
    float arcR = r + 14.0f;

    // Puntos de control sin tapar el FE (que va arriba-derecha del nodo)
    ImVec2 p0, p1, p2, p3;
    if (derecha) {
        // Giro hacia la derecha (horario por arriba-izquierda, lejos del FE)
        p0 = ImVec2(centro.x - arcR * 0.98f, centro.y - arcR * 0.10f);
        p1 = ImVec2(centro.x - arcR * 0.90f, centro.y - arcR * 1.10f);
        p2 = ImVec2(centro.x - arcR * 0.30f, centro.y - arcR * 1.22f);
        p3 = ImVec2(centro.x + arcR * 0.10f, centro.y - arcR * 1.00f);
    } else {
        // Giro hacia la izquierda (antihorario por abajo-derecha, lejos del FE)
        p0 = ImVec2(centro.x + arcR * 0.15f, centro.y + arcR * 1.05f);
        p1 = ImVec2(centro.x + arcR * 0.85f, centro.y + arcR * 1.05f);
        p2 = ImVec2(centro.x + arcR * 1.12f, centro.y + arcR * 0.45f);
        p3 = ImVec2(centro.x + arcR * 0.95f, centro.y - arcR * 0.10f);
    }

    dl->AddBezierCubic(p0, p1, p2, p3, col, 3.0f, 18);

    // Punta de flecha en p3 orientada segun tangente (p3 - p2)
    float dx = p3.x - p2.x;
    float dy = p3.y - p2.y;
    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.001f) {
        dx /= len;
        dy /= len;
        float nx = -dy;
        float ny = dx;
        float sz = 9.0f;
        ImVec2 tip = p3;
        ImVec2 a(tip.x - dx * sz + nx * sz * 0.55f, tip.y - dy * sz + ny * sz * 0.55f);
        ImVec2 b(tip.x - dx * sz - nx * sz * 0.55f, tip.y - dy * sz - ny * sz * 0.55f);
        dl->AddTriangleFilled(tip, a, b, col);
    }

    const char* lbl = (etiqueta && etiqueta[0] != '\0') ? etiqueta : (derecha ? "Derecha" : "Izquierda");
    ImVec2 ts = ImGui::CalcTextSize(lbl);

    // Colocar la etiqueta donde quepa dentro del recuadro sin tapar el FE ni salirse del borde
    float lx = derecha ? (centro.x - r - 18.0f - ts.x) : (centro.x + r + 18.0f);
    if (lx + ts.x + 12.0f > canvasRight) {
        lx = centro.x - r - 18.0f - ts.x;
    }
    if (lx < canvasLeft + 10.0f) {
        lx = centro.x + r + 18.0f;
    }
    lx = std::max(canvasLeft + 10.0f, std::min(lx, canvasRight - ts.x - 14.0f));

    float ly = derecha ? (centro.y - r - 14.0f) : (centro.y + r * 0.35f);
    ly = std::max(canvasTop + 8.0f, ly);

    dl->AddRectFilled(ImVec2(lx - 6, ly - 3), ImVec2(lx + ts.x + 6, ly + ts.y + 3), IM_COL32(255, 240, 240, 240), 6.0f);
    dl->AddRect(ImVec2(lx - 6, ly - 3), ImVec2(lx + ts.x + 6, ly + ts.y + 3), col, 6.0f, 0, 1.5f);
    dl->AddText(ImVec2(lx, ly), col, lbl);
}

// ---------------------------------------------------------------------------
// Renderizado del arbol (sin scroll horizontal, fluido a 60fps)
// ---------------------------------------------------------------------------

struct RenderNode {
    int dato;
    int fe;
    int nivel;
    int izqIdx;
    int derIdx;
    float targetX;
    float targetY;
    float x;
    float y;
    float r;
};

static void construirLayoutDesdeNodo(
    Nodo* n, int nivel, int& k, int total, float xStart, float usableW,
    float yStart, float stepY, std::vector<RenderNode>& out, int& outIdx
) {
    if (!n) { outIdx = -1; return; }
    int leftIdx = -1, rightIdx = -1;
    construirLayoutDesdeNodo(n->izquierdo, nivel + 1, k, total, xStart, usableW, yStart, stepY, out, leftIdx);

    int myIdx = (int)out.size();
    float tx = xStart + usableW * (k + 0.5f) / std::max(1, total);
    float ty = yStart + stepY * (nivel + 0.5f);
    ++k;
    int fe = 0;
    arbol.obtenerFactor(n->dato, fe);
    out.push_back({n->dato, fe, nivel, leftIdx, -1, tx, ty, tx, ty, 22.0f});

    construirLayoutDesdeNodo(n->derecho, nivel + 1, k, total, xStart, usableW, yStart, stepY, out, rightIdx);
    out[myIdx].derIdx = rightIdx;
    outIdx = myIdx;
}

static void construirLayoutDesdeSnapshot(
    const BalanceoSnapshot& snap, int snapIdx, int& k, int total, float xStart, float usableW,
    float yStart, float stepY, std::vector<RenderNode>& out, int& outIdx
) {
    if (snapIdx < 0 || snapIdx >= (int)snap.nodos.size()) { outIdx = -1; return; }
    const SnapNode& sn = snap.nodos[snapIdx];
    int leftIdx = -1, rightIdx = -1;
    construirLayoutDesdeSnapshot(snap, sn.izq, k, total, xStart, usableW, yStart, stepY, out, leftIdx);

    int myIdx = (int)out.size();
    float tx = xStart + usableW * (k + 0.5f) / std::max(1, total);
    float ty = yStart + stepY * (sn.nivel + 0.5f);
    ++k;
    out.push_back({sn.dato, sn.fe, sn.nivel, leftIdx, -1, tx, ty, tx, ty, 22.0f});

    construirLayoutDesdeSnapshot(snap, sn.der, k, total, xStart, usableW, yStart, stepY, out, rightIdx);
    out[myIdx].derIdx = rightIdx;
    outIdx = myIdx;
}

static void dibujarArbol(float dt) {
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 sz = ImGui::GetContentRegionAvail();
    sz.x = std::max(320.0f, sz.x);
    sz.y = std::max(300.0f, sz.y);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + sz.x, p.y + sz.y), IM_COL32(250, 253, 251, 255), 14.0f);
    dl->AddRect(p, ImVec2(p.x + sz.x, p.y + sz.y), IM_COL32(48, 151, 101, 255), 14.0f, 0, 2.5f);

    float topMargin = 14.0f;
    float bottomMargin = animandoBalanceo ? 62.0f : 14.0f;
    float usableH = std::max(160.0f, sz.y - topMargin - bottomMargin);
    float stepY = usableH / std::max(1, maxNiveles);

    // Guias de niveles
    for (int i = 0; i < maxNiveles; ++i) {
        float y = p.y + topMargin + stepY * (i + 0.5f);
        char lab[24];
        std::snprintf(lab, sizeof(lab), "Nivel %d", i);
        dl->AddText(ImVec2(p.x + 12.0f, y - 8.0f), IM_COL32(115, 148, 128, 150), lab);
        dl->AddLine(ImVec2(p.x + 74.0f, y), ImVec2(p.x + sz.x - 16.0f, y), IM_COL32(119, 172, 143, 55), 1.0f);
    }

    std::vector<RenderNode> nodes;
    int rootRenderIdx = -1;

    if (animandoBalanceo && !pasosBalanceo.empty()) {
        const BalanceoSnapshot& snap = pasosBalanceo[pasoBalanceoActual];
        int total = (int)snap.nodos.size();
        int k = 0;
        float xStart = p.x + 80.0f;
        float usableW = std::max(120.0f, sz.x - 102.0f);
        construirLayoutDesdeSnapshot(snap, snap.raizIdx, k, total, xStart, usableW, p.y + topMargin, stepY, nodes, rootRenderIdx);
    } else {
        Nodo* raiz = arbol.obtenerRaiz();
        if (raiz) {
            int total = contarNodos(raiz);
            int k = 0;
            float xStart = p.x + 80.0f;
            float usableW = std::max(120.0f, sz.x - 102.0f);
            construirLayoutDesdeNodo(raiz, 0, k, total, xStart, usableW, p.y + topMargin, stepY, nodes, rootRenderIdx);
        }
    }

    if (nodes.empty()) {
        const char* t = "Árbol vacío - Inserta nodos para comenzar";
        ImVec2 ts = ImGui::CalcTextSize(t);
        dl->AddText(ImVec2(p.x + (sz.x - ts.x) * 0.5f, p.y + sz.y * 0.5f - ts.y * 0.5f), IM_COL32(100, 130, 112, 220), t);
    } else {
        int total = (int)nodes.size();
        float maxRByW = (sz.x - 108.0f) / std::max(1.0f, total * 2.4f);
        float maxRByH = stepY * 0.40f;
        float targetR = std::max(12.0f, std::min(24.0f, std::min(maxRByW, maxRByH)));
        float smooth = 1.0f - std::exp(-dt * 13.0f * std::max(0.5f, velocidad));

        // Actualizar interpolacion fluida de cada nodo
        for (auto& rn : nodes) {
            AnimNodeState& st = animNodos[rn.dato];
            if (!st.initialized) {
                st.x = rn.targetX;
                st.y = rn.targetY;
                st.r = targetR * 0.4f;
                st.initialized = true;
            } else {
                st.x += (rn.targetX - st.x) * smooth;
                st.y += (rn.targetY - st.y) * smooth;
                st.r += (targetR - st.r) * smooth;
            }
            rn.x = st.x;
            rn.y = st.y;
            rn.r = st.r;
        }

        // Construir conjunto de nodos activos en la animacion de busqueda/eliminacion/recorrido
        std::vector<int> visitadosHastaAhora;
        int nodoActualAnim = -1;
        bool animFinalizada = false;
        if (opAnim != ANIM_NINGUNA && !animSecuencia.empty()) {
            int limite = std::min(animIndice + 1, (int)animSecuencia.size());
            for (int i = 0; i < limite; ++i) {
                visitadosHastaAhora.push_back(animSecuencia[i]);
            }
            nodoActualAnim = visitadosHastaAhora.back();
            animFinalizada = (animIndice >= (int)animSecuencia.size() - 1);
        }

        auto esAristaEnCamino = [&](int padreVal, int hijoVal) -> bool {
            if (opAnim == ANIM_NINGUNA) return false;
            const auto& lista = (opAnim == ANIM_BUSCAR && animFinalizada && animEncontrado) ? animCamino : visitadosHastaAhora;
            for (size_t i = 0; i + 1 < lista.size(); ++i) {
                if (lista[i] == padreVal && lista[i + 1] == hijoVal) return true;
            }
            return contiene(lista, padreVal) && contiene(lista, hijoVal);
        };

        // 1. Dibujar aristas
        for (const auto& rn : nodes) {
            int hijos[2] = {rn.izqIdx, rn.derIdx};
            for (int hIdx : hijos) {
                if (hIdx < 0) continue;
                const auto& ch = nodes[hIdx];
                ImU32 edgeCol = IM_COL32(138, 174, 152, 200);
                float thickness = 2.0f;

                if (esAristaEnCamino(rn.dato, ch.dato)) {
                    if (opAnim == ANIM_ELIMINAR) {
                        edgeCol = IM_COL32(215, 72, 78, 255);
                        thickness = 3.5f;
                    } else if (opAnim == ANIM_BUSCAR) {
                        edgeCol = IM_COL32(210, 158, 44, 255);
                        thickness = 3.5f;
                    } else if (opAnim == ANIM_RECORRIDO) {
                        edgeCol = IM_COL32(218, 168, 38, 240);
                        thickness = 3.2f;
                    } else if (opAnim == ANIM_INSERTAR) {
                        edgeCol = IM_COL32(38, 168, 102, 240);
                        thickness = 3.2f;
                    }
                }
                dl->AddLine(ImVec2(rn.x, rn.y), ImVec2(ch.x, ch.y), edgeCol, thickness);
            }
        }

        // 2. Dibujar nodos (normalmente fondo blanco + contorno verde)
        int pivoteRotIdx = -1;
        for (int i = 0; i < (int)nodes.size(); ++i) {
            const auto& rn = nodes[i];
            ImU32 edgeCol = IM_COL32(43, 135, 91, 255);
            ImU32 fillCol = IM_COL32(255, 255, 255, 255);
            ImU32 txtCol  = IM_COL32(26, 48, 35, 255);
            float borderW = 2.4f;

            if (rn.nivel >= maxNiveles) {
                edgeCol = IM_COL32(160, 160, 160, 140);
            }

            // Resaltado sutil al recien insertar
            if (timerRecienInsertado > 0.0f && rn.dato == nodoRecienInsertado && opAnim == ANIM_NINGUNA && !animandoBalanceo) {
                fillCol = IM_COL32(226, 250, 236, 255);
                edgeCol = IM_COL32(34, 158, 92, 255);
                borderW = 3.2f;
            }

            // Resaltado durante operaciones (Imagen 3: verde buscar, rojo eliminar)
            if (opAnim == ANIM_BUSCAR && contiene(visitadosHastaAhora, rn.dato)) {
                if (animFinalizada && animEncontrado && rn.dato == animObjetivo) {
                    fillCol = IM_COL32(204, 246, 218, 255);
                    edgeCol = IM_COL32(28, 145, 82, 255);
                    borderW = 3.5f;
                } else if (rn.dato == nodoActualAnim || contiene(animCamino, rn.dato)) {
                    fillCol = IM_COL32(254, 239, 195, 255);
                    edgeCol = IM_COL32(204, 148, 36, 255);
                    borderW = 3.0f;
                }
            } else if (opAnim == ANIM_ELIMINAR && contiene(visitadosHastaAhora, rn.dato)) {
                if (animEncontrado && rn.dato == animObjetivo && (animFinalizada || rn.dato == nodoActualAnim)) {
                    fillCol = IM_COL32(255, 218, 222, 255);
                    edgeCol = IM_COL32(215, 48, 58, 255);
                    borderW = 3.6f;
                } else {
                    fillCol = IM_COL32(255, 234, 226, 255);
                    edgeCol = IM_COL32(212, 96, 68, 255);
                    borderW = 3.0f;
                }
            } else if (opAnim == ANIM_INSERTAR && contiene(visitadosHastaAhora, rn.dato)) {
                if (rn.dato == nodoActualAnim) {
                    fillCol = IM_COL32(204, 246, 218, 255);
                    edgeCol = IM_COL32(28, 148, 84, 255);
                    borderW = 3.5f;
                } else {
                    fillCol = IM_COL32(254, 239, 195, 255);
                    edgeCol = IM_COL32(204, 148, 36, 255);
                    borderW = 3.0f;
                }
            } else if (opAnim == ANIM_RECORRIDO && contiene(visitadosHastaAhora, rn.dato)) {
                if (rn.dato == nodoActualAnim) {
                    fillCol = IM_COL32(254, 226, 120, 255);
                    edgeCol = IM_COL32(215, 155, 22, 255);
                    borderW = 3.5f;
                } else {
                    fillCol = IM_COL32(255, 244, 194, 255);
                    edgeCol = IM_COL32(212, 164, 42, 255);
                    borderW = 2.8f;
                }
            }

            // Resaltado del nodo pivote durante balanceo paso a paso
            if (animandoBalanceo && !pasosBalanceo.empty()) {
                const auto& snap = pasosBalanceo[pasoBalanceoActual];
                if (!snap.rotTipo.empty() && rn.dato == snap.rotNodo) {
                    pivoteRotIdx = i;
                    fillCol = IM_COL32(255, 236, 236, 255);
                    edgeCol = IM_COL32(215, 52, 60, 255);
                    borderW = 3.4f;
                }
            }

            dl->AddCircleFilled(ImVec2(rn.x, rn.y), rn.r, fillCol, 40);
            dl->AddCircle(ImVec2(rn.x, rn.y), rn.r, edgeCol, 40, borderW);

            char buf[24];
            std::snprintf(buf, sizeof(buf), "%d", rn.dato);
            ImVec2 ts = ImGui::CalcTextSize(buf);
            dl->AddText(ImVec2(rn.x - ts.x * 0.5f, rn.y - ts.y * 0.5f), txtCol, buf);

            if (mostrarFactores || animandoBalanceo) {
                char f[16];
                std::snprintf(f, sizeof(f), "%d", rn.fe);
                ImU32 feCol = (rn.fe < -1 || rn.fe > 1) ? IM_COL32(215, 42, 52, 255) : IM_COL32(180, 55, 62, 225);
                dl->AddText(ImVec2(rn.x + rn.r - 3.0f, rn.y - rn.r - 11.0f), feCol, f);
            }
        }

        // 3. Flecha curva de rotacion (Imagen 2)
        if (pivoteRotIdx >= 0) {
            const auto& piv = nodes[pivoteRotIdx];
            const std::string& rTipo = pasosBalanceo[pasoBalanceoActual].rotTipo;
            bool esDerecha = (rTipo.find("Giro a la derecha") != std::string::npos);
            bool esDoble = (rTipo.find("Doble") != std::string::npos);
            const char* etq = esDoble
                ? (esDerecha ? "Doble: Derecha" : "Doble: Izquierda")
                : (esDerecha ? "Simple: Derecha" : "Simple: Izquierda");
            dibujarFlechaRotacion(dl, ImVec2(piv.x, piv.y), piv.r, esDerecha, etq, p.x, p.x + sz.x, p.y);
        }
    }

    // Nodo flotante viajando desde la esquina superior derecha durante ANIM_INSERTAR
    if (opAnim == ANIM_INSERTAR && insEsperandoEnlace) {
        float floatR = 22.0f;
        if (!nodes.empty()) floatR = nodes[0].r;

        if (!insFloatInit) {
            insFloatX = p.x + sz.x - floatR - 20.0f;
            insFloatY = p.y + floatR + 20.0f;
            insFloatInit = true;
        }

        float targetX = p.x + 80.0f + std::max(120.0f, sz.x - 102.0f) * 0.5f;
        float targetY = p.y + topMargin + stepY * 0.5f;
        float compX = targetX, compY = targetY;
        bool hasComp = false;

        if (!insEnArbolVacio && !animSecuencia.empty() && !nodes.empty()) {
            int idx = std::min(animIndice, (int)animSecuencia.size() - 1);
            int compVal = animSecuencia[idx];
            for (const auto& rn : nodes) {
                if (rn.dato == compVal) {
                    compX = rn.x;
                    compY = rn.y;
                    hasComp = true;
                    float side = (animObjetivo < rn.dato) ? -1.45f : 1.45f;
                    targetX = rn.x + side * (rn.r + 10.0f);
                    targetY = rn.y - rn.r * 0.75f;
                    break;
                }
            }
        }

        float smoothFloat = 1.0f - std::exp(-dt * 10.0f * std::max(0.5f, velocidad));
        insFloatX += (targetX - insFloatX) * smoothFloat;
        insFloatY += (targetY - insFloatY) * smoothFloat;

        if (hasComp) {
            dl->AddLine(ImVec2(insFloatX, insFloatY), ImVec2(compX, compY), IM_COL32(38, 168, 102, 180), 2.5f);
        }

        dl->AddCircleFilled(ImVec2(insFloatX, insFloatY), floatR, IM_COL32(204, 248, 220, 255), 40);
        dl->AddCircle(ImVec2(insFloatX, insFloatY), floatR, IM_COL32(24, 145, 80, 255), 40, 3.2f);

        char buf[24];
        std::snprintf(buf, sizeof(buf), "%d", animObjetivo);
        ImVec2 ts = ImGui::CalcTextSize(buf);
        dl->AddText(ImVec2(insFloatX - ts.x * 0.5f, insFloatY - ts.y * 0.5f), IM_COL32(20, 52, 34, 255), buf);
    }

    // Barra flotante de pasos en la parte inferior del cuadro del arbol (no interfiere con el arbol)
    if (animandoBalanceo && !pasosBalanceo.empty()) {
        float barH = 44.0f;
        ImGui::SetCursorScreenPos(ImVec2(p.x + 14.0f, p.y + sz.y - barH - 10.0f));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.06f, 0.16f, 0.11f, 0.96f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.22f, 0.62f, 0.40f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 7.0f));
        ImGui::BeginChild("banner_balanceo", ImVec2(sz.x - 28.0f, barH), true, ImGuiWindowFlags_NoScrollbar);
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(ImVec4(0.45f, 0.92f, 0.66f, 1.0f), "%s", pasosBalanceo[pasoBalanceoActual].descripcion.c_str());

        float ctrlW = 315.0f;
        ImGui::SameLine(std::max(10.0f, ImGui::GetWindowWidth() - ctrlW));
        ImGui::BeginDisabled(pasoBalanceoActual <= 0);
        if (ImGui::Button("< Ant", ImVec2(62, 28))) {
            --pasoBalanceoActual;
            balanceoPausado = true;
            timerBalanceo = 0.0f;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button(balanceoPausado ? "Reanudar" : "Pausar", ImVec2(82, 28))) {
            balanceoPausado = !balanceoPausado;
        }
        ImGui::SameLine();
        ImGui::BeginDisabled(pasoBalanceoActual >= (int)pasosBalanceo.size() - 1);
        if (ImGui::Button("Sig >", ImVec2(62, 28))) {
            ++pasoBalanceoActual;
            timerBalanceo = 0.0f;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Finalizar", ImVec2(80, 28))) {
            animandoBalanceo = false;
            mostrarFactores = false;
            registrar("Balanceo completado.");
            if (!colaInsercion.empty()) iniciarSiguienteInsercion();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
    }

    // Notificacion en la esquina inferior derecha del cuadro del arbol
    if (notifVisible) {
        float notifW = std::min(370.0f, sz.x - 28.0f);
        float textW = std::max(120.0f, notifW - 28.0f);
        ImVec2 msgSz = ImGui::CalcTextSize(notifMensaje.c_str(), nullptr, false, textW);
        float notifH = std::max(68.0f, msgSz.y + 50.0f);
        float offsetBottom = animandoBalanceo ? 64.0f : 12.0f;

        ImGui::SetCursorScreenPos(ImVec2(p.x + sz.x - notifW - 14.0f, p.y + sz.y - notifH - offsetBottom));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.14f, 0.07f, 0.08f, 0.96f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.86f, 0.30f, 0.32f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 9.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.0f, 3.0f));
        ImGui::BeginChild("toast_notif", ImVec2(notifW, notifH), true, ImGuiWindowFlags_NoScrollbar);

        if (gBoldFont) ImGui::PushFont(gBoldFont);
        ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.50f, 1.0f), "%s", notifTitulo.c_str());
        if (gBoldFont) ImGui::PopFont();

        ImGui::SameLine(notifW - 36.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.16f, 0.18f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.68f, 0.22f, 0.25f, 1.0f));
        if (ImGui::Button("X##cerrar_notif", ImVec2(24, 24))) {
            notifVisible = false;
        }
        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar();

        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + textW);
        ImGui::TextUnformatted(notifMensaje.c_str());
        ImGui::PopTextWrapPos();
        ImGui::EndChild();
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(2);
    }

    ImGui::SetCursorScreenPos(p);
    ImGui::Dummy(sz);
}

// ---------------------------------------------------------------------------
// Tarjeta de estadistica en la barra superior (compacta y centrada)
// ---------------------------------------------------------------------------

static void dibujarTarjeta(const char* id, const char* titulo, const char* valor, ImVec4 colorValor, float ancho) {
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.065f, 0.135f, 0.102f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.22f, 0.55f, 0.37f, 0.90f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 4.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(4.0f, 1.0f));
    ImGui::BeginChild(id, ImVec2(ancho, 44.0f), true, ImGuiWindowFlags_NoScrollbar);
    float innerW = ImGui::GetContentRegionAvail().x;
    ImVec2 ts1 = ImGui::CalcTextSize(titulo);
    ImVec2 ts2 = ImGui::CalcTextSize(valor);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (innerW - ts1.x) * 0.5f));
    ImGui::TextColored(ImVec4(0.68f, 0.85f, 0.75f, 1.0f), "%s", titulo);
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (innerW - ts2.x) * 0.5f));
    ImGui::TextColored(colorValor, "%s", valor);
    ImGui::EndChild();
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(2);
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------

int ejecutarVisualizadorAVL() {
    if (!glfwInit()) return 1;
    const char* glsl = "#version 130";
    GLFWwindow* window = glfwCreateWindow(1440, 900, "AVL Visualizador | Estructuras de Datos", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImFont* regular = io.Fonts->AddFontFromFileTTF("fonts/Inter-Regular.ttf", 17.0f);
    ImFont* bold = io.Fonts->AddFontFromFileTTF("fonts/Inter-Bold.ttf", 19.0f);
    if (!regular) regular = io.Fonts->AddFontDefault();
    if (!bold) bold = regular;
    gBoldFont = bold;

    ImGui::StyleColorsDark();
    ImGuiStyle& st = ImGui::GetStyle();
    st.WindowRounding = 12.0f;
    st.ChildRounding = 12.0f;
    st.FrameRounding = 8.0f;
    st.GrabRounding = 8.0f;
    st.PopupRounding = 10.0f;
    st.ChildBorderSize = 1.5f;
    st.FrameBorderSize = 1.0f;
    st.WindowPadding = ImVec2(14.0f, 12.0f);
    st.FramePadding = ImVec2(10.0f, 7.0f);
    st.ItemSpacing = ImVec2(9.0f, 8.0f);

    // Paleta verde profesional (Imagen 4 + Imagen 1)
    st.Colors[ImGuiCol_WindowBg]         = ImVec4(0.045f, 0.092f, 0.070f, 1.0f);
    st.Colors[ImGuiCol_ChildBg]          = ImVec4(0.072f, 0.140f, 0.108f, 1.0f);
    st.Colors[ImGuiCol_PopupBg]          = ImVec4(0.065f, 0.130f, 0.100f, 0.98f);
    st.Colors[ImGuiCol_MenuBarBg]        = ImVec4(0.055f, 0.115f, 0.088f, 1.0f);
    st.Colors[ImGuiCol_Border]           = ImVec4(0.18f, 0.46f, 0.32f, 0.80f);
    st.Colors[ImGuiCol_FrameBg]          = ImVec4(0.11f, 0.24f, 0.17f, 1.0f);
    st.Colors[ImGuiCol_FrameBgHovered]   = ImVec4(0.15f, 0.34f, 0.24f, 1.0f);
    st.Colors[ImGuiCol_FrameBgActive]    = ImVec4(0.18f, 0.42f, 0.29f, 1.0f);
    st.Colors[ImGuiCol_Button]           = ImVec4(0.13f, 0.42f, 0.27f, 1.0f);
    st.Colors[ImGuiCol_ButtonHovered]    = ImVec4(0.18f, 0.54f, 0.35f, 1.0f);
    st.Colors[ImGuiCol_ButtonActive]     = ImVec4(0.10f, 0.33f, 0.21f, 1.0f);
    st.Colors[ImGuiCol_Header]           = ImVec4(0.15f, 0.44f, 0.29f, 1.0f);
    st.Colors[ImGuiCol_HeaderHovered]    = ImVec4(0.20f, 0.54f, 0.36f, 1.0f);
    st.Colors[ImGuiCol_CheckMark]        = ImVec4(0.38f, 0.88f, 0.58f, 1.0f);
    st.Colors[ImGuiCol_SliderGrab]       = ImVec4(0.32f, 0.78f, 0.52f, 1.0f);
    st.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.42f, 0.90f, 0.62f, 1.0f);
    st.Colors[ImGuiCol_TitleBgActive]    = ImVec4(0.10f, 0.30f, 0.20f, 1.0f);

    arbol.establecerNivelesMaximos(maxNiveles);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        float dt = io.DeltaTime;
        if (timerRecienInsertado > 0.0f) timerRecienInsertado = std::max(0.0f, timerRecienInsertado - dt);
        if (notifVisible) {
            notifTimer -= dt;
            if (notifTimer <= 0.0f) notifVisible = false;
        }

        // Avance automatico del balanceo paso a paso
        if (animandoBalanceo && !balanceoPausado && !pasosBalanceo.empty()) {
            timerBalanceo += dt;
            float espera = 1.25f / std::max(0.25f, velocidad);
            if (timerBalanceo >= espera) {
                timerBalanceo = 0.0f;
                if (pasoBalanceoActual < (int)pasosBalanceo.size() - 1) {
                    ++pasoBalanceoActual;
                    if (pasoBalanceoActual == (int)pasosBalanceo.size() - 1) {
                        registrar("Rotaciones completadas: arbol equilibrado.");
                    }
                } else {
                    animandoBalanceo = false;
                    mostrarFactores = false;
                    if (!colaInsercion.empty()) iniciarSiguienteInsercion();
                }
            }
        }

        // Avance automatico de insercion, busqueda, eliminacion y recorrido
        if (opAnim == ANIM_INSERTAR) {
            animTimer += dt;
            if (insEsperandoEnlace) {
                float espera = 0.52f / std::max(0.25f, velocidad);
                if (animTimer >= espera) {
                    animTimer = 0.0f;
                    if (!insEnArbolVacio && animIndice < (int)animSecuencia.size() - 1) {
                        ++animIndice;
                    } else {
                        ResultadoOperacion r = arbol.insertar(animObjetivo);
                        if (r.correcto) {
                            AnimNodeState& stNode = animNodos[animObjetivo];
                            stNode.x = insFloatX;
                            stNode.y = insFloatY;
                            stNode.r = 22.0f;
                            stNode.initialized = true;
                            nodoRecienInsertado = animObjetivo;
                            timerRecienInsertado = 1.0f;
                            registrar("Insertado: " + std::to_string(animObjetivo));
                        } else {
                            registrar("No se puede ingresar " + std::to_string(animObjetivo) + ": " + r.mensaje);
                        }
                        insEsperandoEnlace = false;
                    }
                }
            } else {
                float esperaEnlace = 0.48f / std::max(0.25f, velocidad);
                if (animTimer >= esperaEnlace) {
                    animTimer = 0.0f;
                    opAnim = ANIM_NINGUNA;
                    if (!arbol.estaVacio() && !arbol.estaBalanceado()) {
                        verificarDesbalanceYNotificar();
                    } else if (!colaInsercion.empty()) {
                        iniciarSiguienteInsercion();
                    }
                }
            }
        } else if (opAnim != ANIM_NINGUNA && !animSecuencia.empty()) {
            if (!animEnPausaFinal) {
                animTimer += dt;
                float espera = 0.45f / std::max(0.25f, velocidad);
                if (animTimer >= espera) {
                    animTimer = 0.0f;
                    if (animIndice < (int)animSecuencia.size() - 1) {
                        ++animIndice;
                    } else if (opAnim == ANIM_ELIMINAR && animEsperandoBorrado) {
                        // Pausa breve mostrando el nodo en rojo antes de eliminarlo
                        animEsperandoBorrado = false;
                        ResultadoOperacion r = arbol.eliminar(animObjetivo, animMetodoElim);
                        registrar(r.mensaje);
                        opAnim = ANIM_NINGUNA;
                        verificarDesbalanceYNotificar();
                    } else if (opAnim == ANIM_BUSCAR) {
                        if (!animEncontrado) {
                            mostrarNotificacion("Clave no encontrada", "La clave " + std::to_string(animObjetivo) + " no existe en el árbol.");
                            opAnim = ANIM_NINGUNA;
                        } else {
                            animEnPausaFinal = true;
                            animHoldTimer = 2.2f;
                        }
                    } else if (opAnim == ANIM_RECORRIDO) {
                        animEnPausaFinal = true;
                        animHoldTimer = 2.0f;
                    } else {
                        opAnim = ANIM_NINGUNA;
                    }
                }
            } else {
                animHoldTimer -= dt;
                if (animHoldTimer <= 0.0f) {
                    animEnPausaFinal = false;
                    opAnim = ANIM_NINGUNA;
                }
            }
        }

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin(
            "AVL Visualizador", nullptr,
            ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoTitleBar
        );

        // Barra de menu superior (estilo Imagen 4: Árbol, Niveles máximos, Ayuda)
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("Árbol")) {
                if (ImGui::MenuItem("Limpiar árbol")) {
                    limpiarTodo();
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Salir")) {
                    glfwSetWindowShouldClose(window, GLFW_TRUE);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Niveles máximos")) {
                int presets[] = {3, 4, 5, 6, 7, 8, 10, 12};
                for (int pVal : presets) {
                    char lbl[32];
                    std::snprintf(lbl, sizeof(lbl), "%d niveles", pVal);
                    if (ImGui::MenuItem(lbl, nullptr, maxNiveles == pVal)) {
                        maxNiveles = pVal;
                        arbol.establecerNivelesMaximos(maxNiveles);
                    }
                }
                ImGui::Separator();
                ImGui::SetNextItemWidth(160.0f);
                if (ImGui::SliderInt("Personalizado", &maxNiveles, 1, 12)) {
                    arbol.establecerNivelesMaximos(maxNiveles);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Ayuda")) {
                if (ImGui::MenuItem("Acerca del Visualizador AVL")) {
                    abrirPopupAyuda = true;
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }

        // Fila superior unificada: Titulo + Velocidad + Tarjetas + Acciones + Pestanas
        ImGui::BeginGroup();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10.0f);
        ImGui::PushFont(bold);
        ImGui::TextColored(ImVec4(0.32f, 0.86f, 0.56f, 1.0f), "AVL");
        ImGui::SameLine(0, 6);
        ImGui::Text("Visualizador");
        ImGui::PopFont();
        ImGui::EndGroup();

        ImGui::SameLine(0, 14.0f);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.065f, 0.135f, 0.102f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 8.0f));
        ImGui::BeginChild("barra_velocidad", ImVec2(205.0f, 44.0f), true, ImGuiWindowFlags_NoScrollbar);
        ImGui::AlignTextToFramePadding();
        ImGui::Text("Vel.");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1);
        ImGui::SliderFloat("##vel", &velocidad, 0.25f, 2.50f, "%.2fx");
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();

        ImGui::SameLine(0, 8.0f);
        int nNodos = contarNodos(arbol.obtenerRaiz());
        int alt = alturaArbol(arbol.obtenerRaiz());
        bool bal = arbol.estaBalanceado();
        char bufNodos[16], bufAlt[16];
        std::snprintf(bufNodos, sizeof(bufNodos), "%d", nNodos);
        std::snprintf(bufAlt, sizeof(bufAlt), "%d", alt);

        dibujarTarjeta("card_nodos", "Nodos", bufNodos, ImVec4(0.48f, 0.94f, 0.68f, 1.0f), 86.0f);
        ImGui::SameLine(0, 8.0f);
        dibujarTarjeta("card_alt", "Altura", bufAlt, ImVec4(0.48f, 0.94f, 0.68f, 1.0f), 86.0f);
        ImGui::SameLine(0, 8.0f);
        dibujarTarjeta(
            "card_estado", "Estado",
            bal ? "Balanceado" : "Desbalanceado",
            bal ? ImVec4(0.38f, 0.92f, 0.62f, 1.0f) : ImVec4(1.0f, 0.45f, 0.42f, 1.0f),
            148.0f
        );

        // Pestanas superiores del panel derecho en la misma fila
        float leftW = ImGui::GetWindowWidth() * 0.67f;
        ImGui::SameLine(leftW + 4.0f);
        ImGui::BeginGroup();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 2.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, !verHistorial ? ImVec4(0.20f, 0.60f, 0.39f, 1.0f) : ImVec4(0.10f, 0.25f, 0.18f, 1.0f));
        if (ImGui::Button("Operaciones", ImVec2(145, 40))) verHistorial = false;
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, verHistorial ? ImVec4(0.20f, 0.60f, 0.39f, 1.0f) : ImVec4(0.10f, 0.25f, 0.18f, 1.0f));
        if (ImGui::Button("Historial", ImVec2(145, 40))) verHistorial = true;
        ImGui::PopStyleColor();
        ImGui::EndGroup();

        // Zona izquierda: Caja del arbol + Caja inferior de recorrido/camino
        ImGui::BeginChild("zona_izquierda", ImVec2(leftW - 18.0f, 0), false);
        ImGui::BeginChild("arbol", ImVec2(0, ImGui::GetContentRegionAvail().y * 0.80f), false, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        dibujarArbol(dt);
        ImGui::EndChild();

        ImGui::BeginChild("resultado", ImVec2(0, 0), true);
        ImGui::TextColored(ImVec4(0.45f, 0.88f, 0.64f, 1.0f), "RECORRIDO / CAMINO");
        ImGui::SameLine();
        ImGui::TextDisabled("- %s", tituloRecorrido.c_str());
        ImGui::Separator();
        if (recorridoActual.empty()) {
            ImGui::TextDisabled("Los nodos visitados aparecerán aquí.");
        } else {
            for (size_t i = 0; i < recorridoActual.size(); ++i) {
                if (i > 0) {
                    ImGui::SameLine(0, 6);
                    ImGui::TextDisabled("->");
                }
                ImGui::SameLine(0, 6);
                ImGui::TextColored(ImVec4(0.55f, 0.94f, 0.72f, 1.0f), "[ %d ]", recorridoActual[i]);
            }
        }
        ImGui::EndChild();
        ImGui::EndChild();

        // Panel derecho: Operaciones o Historial
        ImGui::SameLine();
        ImGui::BeginChild("panel_derecho", ImVec2(0, 0), true);
        if (verHistorial) {
            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.48f, 0.92f, 0.66f, 1.0f), "HISTORIAL DE OPERACIONES");
            ImGui::PopFont();
            ImGui::SameLine(ImGui::GetContentRegionAvail().x - 85.0f);
            if (ImGui::Button("Limpiar##hist", ImVec2(80, 26))) historial.clear();
            ImGui::Separator();
            ImGui::BeginChild("lista_hist", ImVec2(0, -36.0f), false);
            for (const auto& h : historial) {
                ImGui::BulletText("%s", h.c_str());
            }
            ImGui::EndChild();
        } else {
            ImGui::Checkbox("Factores FE", &mostrarFactores);
            ImGui::SameLine(ImGui::GetContentRegionAvail().x - 116.0f);
            if (ImGui::Button("Limpiar árbol", ImVec2(116, 30))) {
                limpiarTodo();
            }
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.48f, 0.92f, 0.66f, 1.0f), "INSERTAR NODOS");
            ImGui::PopFont();

            float halfW = (ImGui::GetContentRegionAvail().x - 8.0f) * 0.5f;
            ImGui::PushStyleColor(ImGuiCol_Button, modoUno ? ImVec4(0.24f, 0.68f, 0.44f, 1.0f) : ImVec4(0.10f, 0.24f, 0.17f, 1.0f));
            if (ImGui::Button("Uno", ImVec2(halfW, 32))) modoUno = true;
            ImGui::PopStyleColor();
            ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Button, !modoUno ? ImVec4(0.24f, 0.68f, 0.44f, 1.0f) : ImVec4(0.10f, 0.24f, 0.17f, 1.0f));
            if (ImGui::Button("Varios", ImVec2(halfW, 32))) modoUno = false;
            ImGui::PopStyleColor();

            if (modoUno) {
                ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 76.0f);
                ImGui::InputInt("##val_uno", &valorUno, 0, 0);
                ImGui::SameLine();
                if (ImGui::Button("-##uno", ImVec2(32, 32))) --valorUno;
                ImGui::SameLine();
                if (ImGui::Button("+##uno", ImVec2(32, 32))) ++valorUno;
            } else {
                ImGui::SetNextItemWidth(-1);
                ImGui::InputText("##val_varios", entradaVarios, sizeof(entradaVarios));
                ImGui::TextDisabled("Ej: 40, 20, 60, 10, 30");
            }

            if (ImGui::Button("INSERTAR", ImVec2(-1, 36))) {
                procesarInsercion();
            }

            if (!bal && !arbol.estaVacio()) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.34f, 0.22f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.86f, 0.42f, 0.28f, 1.0f));
                if (ImGui::Button("BALANCEAR AHORA", ImVec2(-1, 38))) {
                    iniciarBalanceo();
                }
                ImGui::PopStyleColor(2);
            } else {
                if (ImGui::Button("BALANCEAR", ImVec2(-1, 36))) {
                    iniciarBalanceo();
                }
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.48f, 0.92f, 0.66f, 1.0f), "BUSCAR");
            ImGui::PopFont();
            ImGui::SetNextItemWidth(-1);
            ImGui::InputTextWithHint("##clave", "Clave numérica...", claveTexto, sizeof(claveTexto));

            const char* bs[] = {"Por anchura (BFS)", "Por profundidad (DFS)"};
            ImGui::SetNextItemWidth(-1);
            ImGui::Combo("##busq", &metodoBusqueda, bs, 2);
            if (ImGui::Button("BUSCAR", ImVec2(-1, 34))) {
                iniciarBusqueda();
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.48f, 0.92f, 0.66f, 1.0f), "ELIMINAR");
            ImGui::PopFont();
            const char* es[] = {"Sucesor (menor de mayores)", "Predecesor (mayor de menores)"};
            ImGui::SetNextItemWidth(-1);
            ImGui::Combo("##elim", &metodoEliminacion, es, 2);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.58f, 0.20f, 0.22f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.74f, 0.26f, 0.28f, 1.0f));
            if (ImGui::Button("ELIMINAR", ImVec2(-1, 34))) {
                iniciarEliminacion();
            }
            ImGui::PopStyleColor(2);

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.48f, 0.92f, 0.66f, 1.0f), "RECORRIDOS");
            ImGui::PopFont();
            const char* rs[] = {"Preorden", "Inorden", "Posorden"};
            ImGui::SetNextItemWidth(-1);
            ImGui::Combo("##rec", &tipoRecorrido, rs, 3);
            if (ImGui::Button("MOSTRAR RECORRIDO", ImVec2(-1, 34))) {
                iniciarRecorrido();
            }
        }

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextWrapped("%s", estado.c_str());
        ImGui::EndChild();

        // Ventana emergente al desbalancearse el arbol
        if (abrirPopupDesbalance) {
            ImGui::OpenPopup("Árbol Desbalanceado");
            abrirPopupDesbalance = false;
        }
        if (ImGui::BeginPopupModal("Árbol Desbalanceado", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.38f, 1.0f), "Atención: El árbol está desbalanceado");
            ImGui::PopFont();
            ImGui::Separator();
            int nDesb = contarDesbalanceados(arbol.obtenerRaiz());
            ImGui::Text("Se detectaron %d nodo(s) con factor de equilibrio fuera de [-1, 1].", nDesb);
            ImGui::Text("Los factores de equilibrio (FE) se han activado automáticamente.");
            ImGui::Spacing();
            ImGui::Text("¿Qué desea hacer?");
            ImGui::Spacing();

            if (ImGui::Button("Balancear ahora", ImVec2(170, 36))) {
                ImGui::CloseCurrentPopup();
                iniciarBalanceo();
            }
            ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.22f, 0.30f, 0.25f, 1.0f));
            if (ImGui::Button("Seguir sin balancear", ImVec2(170, 36))) {
                ImGui::CloseCurrentPopup();
                if (!colaInsercion.empty()) iniciarSiguienteInsercion();
            }
            ImGui::PopStyleColor();
            ImGui::EndPopup();
        }

        // Ventana emergente de Ayuda
        if (abrirPopupAyuda) {
            ImGui::OpenPopup("Ayuda - AVL Visualizador");
            abrirPopupAyuda = false;
        }
        if (ImGui::BeginPopupModal("Ayuda - AVL Visualizador", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::PushFont(bold);
            ImGui::TextColored(ImVec4(0.45f, 0.90f, 0.65f, 1.0f), "Guía rápida del Visualizador AVL");
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::BulletText("Nodos normales: fondo blanco con contorno verde.");
            ImGui::BulletText("Buscar: recorre el camino y resalta el nodo encontrado en verde.");
            ImGui::BulletText("Eliminar: resalta el camino y el nodo objetivo en rojo antes de borrarlo.");
            ImGui::BulletText("Recorridos: resalta en amarillo la secuencia visitada.");
            ImGui::BulletText("Balancear: muestra los factores FE, flechas de rotación y pasos interactivos.");
            ImGui::BulletText("Niveles máximos: limita la profundidad máxima desde el menú o la barra superior.");
            ImGui::Spacing();
            if (ImGui::Button("Cerrar", ImVec2(120, 32))) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        ImGui::End();

        ImGui::Render();
        int w = 0, h = 0;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.035f, 0.070f, 0.052f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
