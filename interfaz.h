#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <deque>
#include <functional>
#include <map>

#include "imgui.h"
#include "nodo.h"
#include "operaciones_arbol.h"
#include "validacion.h"

namespace {

// Paleta en distintas tonalidades de verde (lienzo del arbol en blanco puro)
const ImU32 kColLienzoBlanco  = IM_COL32(255, 255, 255, 255);
const ImU32 kColGuiaVerde     = IM_COL32(214, 235, 222, 255);
const ImU32 kColTextoGuiaVerde= IM_COL32(68, 118, 90, 255);
const ImU32 kColLimiteVerde   = IM_COL32(24, 128, 76, 255);

const ImU32 kColArista        = IM_COL32(56, 112, 80, 255);
const ImU32 kColAristaRes     = IM_COL32(22, 163, 74, 255);
const ImU32 kColRelleno       = IM_COL32(212, 240, 222, 255);
const ImU32 kColBorde         = IM_COL32(21, 102, 56, 255);

const ImU32 kColTexto         = IM_COL32(14, 42, 26, 255);
const ImU32 kColTextoFE       = IM_COL32(42, 92, 63, 255);

const ImU32 kColVisitado      = IM_COL32(167, 235, 190, 255);
const ImU32 kColActual        = IM_COL32(52, 211, 115, 255);
const ImU32 kColVerdeExito    = IM_COL32(22, 163, 74, 255);
const ImU32 kColDesbalance    = IM_COL32(180, 232, 198, 255);
const ImU32 kColPivote        = IM_COL32(134, 239, 172, 255);
const ImU32 kColAzulGiro      = IM_COL32(74, 222, 128, 255);

const ImU32 kColFlechaRecta   = IM_COL32(21, 128, 61, 255);
const ImU32 kColFlechaGiro    = IM_COL32(16, 185, 129, 255);

const float kBaseAnimacion    = 0.75f;
const float kBasePausaPaso    = 0.45f;
const float kDuracionFade     = 0.85f;

enum CategoriaLog {
    LOG_SISTEMA = 0,
    LOG_OPERACION,
    LOG_BALANCEO
};

struct EntradaLog {
    CategoriaLog cat;
    string texto;
};

struct FlechaRectaAnim {
    ImVec2 inicio;
    ImVec2 fin;
    float edad;
    float duracion;
};

struct FlechaGiroAnim {
    ImVec2 centro;
    float radio;
    float angInicio;
    float angFin;
    float edad;
    float duracion;
};

string conSigno(int fe)
{
    return (fe > 0) ? "+" + enTexto(fe) : enTexto(fe);
}

string unir(const vector<int>& v, const char* separador)
{
    string s;
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0)
            s += separador;
        s += enTexto(v[i]);
    }
    return s;
}

float easeOutCubic(float t)
{
    float u = 1.0f - t;
    return 1.0f - u * u * u;
}

float acotar(float v, float a, float b)
{
    return v < a ? a : (v > b ? b : v);
}

ImU32 conAlfa(ImU32 col, float alfa)
{
    float a = acotar(alfa, 0.0f, 1.0f);
    unsigned int r = col & 0xFF;
    unsigned int g = (col >> 8) & 0xFF;
    unsigned int b = (col >> 16) & 0xFF;
    unsigned int outA = (unsigned int)(a * 255.0f);
    return (col & 0x00FFFFFFU) | (outA << 24);
}

string describirCasoCorto(const string& caso)
{
    if (caso == "II") return "II (der.)";
    if (caso == "DD") return "DD (izq.)";
    if (caso == "ID") return "ID (izq-der)";
    if (caso == "DI") return "DI (der-izq)";
    return "";
}

bool archivoExiste(const char* ruta)
{
    FILE* f = fopen(ruta, "rb");
    if (f == NULL)
        return false;
    fclose(f);
    return true;
}

vector<string> botones(const char* a, const char* b = NULL, const char* c = NULL)
{
    vector<string> v;
    v.push_back(a);
    if (b) v.push_back(b);
    if (c) v.push_back(c);
    return v;
}

} // namespace

class InterfazArbol
{
public:
    InterfazArbol();
    ~InterfazArbol();

    void dibujar();

    bool debeSalir() const { return salir_; }

    static void configurarImGui(float escalaDPI);

private:
    InterfazArbol(const InterfazArbol&);
    InterfazArbol& operator=(const InterfazArbol&);

    struct Info { int alt; int fe; };
    struct Modal {
        string titulo;
        string texto;
        vector<string> botones;
        function<void(int)> alElegir;
    };
    struct Geo { float x0, y0, sepX, sepY, radio, em; };

    // Interfaz
    void dibujarMenu();
    void dibujarPanel();
    void dibujarLienzo();
    void dibujarAristas(ImDrawList* dl, Nodo* n);
    void dibujarNodos(ImDrawList* dl, Nodo* n);
    void dibujarFlechasAnimadas(ImDrawList* dl);
    void dibujarFlechaRecta(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 col, float grosor) const;
    void dibujarFlechaSemicircular(ImDrawList* dl, ImVec2 centro, float radio,
                                   float a0, float a1, ImU32 col, float grosor) const;
    void dibujarModales();
    ImVec2 aPantalla(const ImVec2& p) const;

    // Tiempo, animacion y layout
    void actualizar(float dt);
    void esperar(float segundos, function<void()> f);
    bool recalcularLayout(bool animar);
    void animarA(function<void()> alTerminar);
    void asignarPosiciones(Nodo* n, int profundidad, int& indice, map<int, ImVec2>& salida);
    int  calcularInfo(Nodo* n);
    ImVec2 posActual(int clave) const;
    void agregarFlechaRecta(const ImVec2& pInicio, const ImVec2& pFin);
    void agregarFlechasGiro(Nodo* pivote, const string& caso, int fe);

    // Operaciones
    void insertar();
    void eliminar();
    void buscar(int metodo);
    void recorrer(int tipo);
    void balancearManual();
    void limpiarArbol();
    void cambiarLimite(int nuevo);
    void mostrarAyuda();

    // Flujo interno
    bool iniciar();
    void finalizar();
    void procesarCola();
    void reproducir(const vector<int>& orden, const string& titulo,
                    function<void()> alTerminar);
    void pasoSecuencia();
    void realizarEliminacion(int clave, bool usarPredecesor, const string& metodo);
    void despuesDeCambio(function<void()> continuar);
    void balancearTodo(function<void()> continuar);
    void siguienteGiro();
    void aplicarGiro();
    void terminarBalanceo();

    // Utilidades
    void aviso(const string& texto);
    void mostrarModal(const string& titulo, const string& texto,
                      const vector<string>& botones,
                      function<void(int)> alElegir);
    void registrar(CategoriaLog cat, const string& texto);
    void limpiarResaltado();

    // Datos del arbol
    Nodo* raiz_;
    int limite_;
    map<int, Info> info_;

    // Estado de la interfaz
    char entrada_[128];
    int comboBusqueda_;
    int comboRecorrido_;
    float velocidadAnim_;
    bool ocupado_;
    bool salir_;
    bool enfocarEntrada_;
    string estado_;
    vector<EntradaLog> log_;
    int logBajar_;
    map<int, ImU32> resaltado_;
    Geo geo_;

    // Flechas animadas con desvanecimiento
    vector<FlechaRectaAnim> flechasRectas_;
    vector<FlechaGiroAnim> flechasGiros_;

    // Layout y animacion
    map<int, ImVec2> pos_;
    map<int, ImVec2> desde_;
    bool animando_;
    float animT_;
    function<void()> alTerminarAnim_;
    int claveNueva_;
    float tNueva_;

    // Espera programada
    bool esperando_;
    float espera_;
    function<void()> alEsperar_;

    // Secuencia
    vector<int> seq_;
    size_t seqIdx_;
    string seqTitulo_;
    string seqTexto_;
    function<void()> alTerminarSeq_;

    // Dialogos
    deque<Modal> modales_;
    bool popupAbierto_;

    // Insercion multiple y balanceo
    vector<int> cola_;
    vector<string> rechazados_;
    int pasosBalanceo_;
    function<void()> continuacion_;
};

// Construccion y configuracion
inline InterfazArbol::InterfazArbol()
    : raiz_(NULL),
      limite_(NIVELES_MAX),
      comboBusqueda_(0),
      comboRecorrido_(0),
      velocidadAnim_(1.0f),
      ocupado_(false),
      salir_(false),
      enfocarEntrada_(true),
      logBajar_(0),
      animando_(false),
      animT_(1.0f),
      claveNueva_(0),
      tNueva_(1.0f),
      esperando_(false),
      espera_(0.0f),
      seqIdx_(0),
      popupAbierto_(false),
      pasosBalanceo_(0)
{
    entrada_[0] = '\0';
    geo_.x0 = geo_.y0 = 0.0f;
    geo_.sepX = geo_.sepY = 1.0f;
    geo_.radio = 10.0f;
    geo_.em = 13.0f;

    estado_ = "Listo. Arbol vacio.";
    registrar(LOG_SISTEMA, "Inicio: arbol vacio.");
    registrar(LOG_OPERACION, "Ingrese claves y pulse Insertar.");
    registrar(LOG_BALANCEO, "Balanceo AVL manual.");
}

inline InterfazArbol::~InterfazArbol()
{
    liberar(raiz_);
    raiz_ = NULL;
}

inline void InterfazArbol::configurarImGui(float escala)
{
    if (escala < 1.0f)
        escala = 1.0f;

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL;
    ImGui::StyleColorsLight();

    ImGuiStyle& st = ImGui::GetStyle();
    st.WindowRounding = 5.0f;
    st.ChildRounding = 5.0f;
    st.FrameRounding = 4.0f;
    st.PopupRounding = 6.0f;
    st.GrabRounding = 4.0f;
    st.ScrollbarRounding = 4.0f;
    st.FramePadding = ImVec2(8.0f, 5.0f);
    st.ItemSpacing = ImVec2(8.0f, 7.0f);
    st.WindowPadding = ImVec2(10.0f, 10.0f);

    // Paleta en distintas tonalidades de verde
    ImVec4* c = st.Colors;
    c[ImGuiCol_WindowBg]         = ImVec4(0.10f, 0.23f, 0.16f, 1.00f); // verde bosque
    c[ImGuiCol_ChildBg]          = ImVec4(0.13f, 0.28f, 0.20f, 1.00f); // verde pino
    c[ImGuiCol_PopupBg]          = ImVec4(0.12f, 0.26f, 0.18f, 1.00f);
    c[ImGuiCol_Border]           = ImVec4(0.24f, 0.48f, 0.34f, 0.70f);
    c[ImGuiCol_Text]             = ImVec4(0.92f, 0.98f, 0.94f, 1.00f); // verde menta muy claro
    c[ImGuiCol_TextDisabled]     = ImVec4(0.56f, 0.74f, 0.63f, 1.00f);

    c[ImGuiCol_MenuBarBg]        = ImVec4(0.08f, 0.19f, 0.13f, 1.00f);
    c[ImGuiCol_Header]           = ImVec4(0.18f, 0.40f, 0.27f, 1.00f);
    c[ImGuiCol_HeaderHovered]    = ImVec4(0.23f, 0.50f, 0.34f, 1.00f);
    c[ImGuiCol_HeaderActive]     = ImVec4(0.28f, 0.58f, 0.40f, 1.00f);

    c[ImGuiCol_FrameBg]          = ImVec4(0.17f, 0.36f, 0.25f, 1.00f);
    c[ImGuiCol_FrameBgHovered]   = ImVec4(0.22f, 0.45f, 0.31f, 1.00f);
    c[ImGuiCol_FrameBgActive]    = ImVec4(0.26f, 0.53f, 0.36f, 1.00f);

    c[ImGuiCol_Button]           = ImVec4(0.18f, 0.44f, 0.29f, 1.00f);
    c[ImGuiCol_ButtonHovered]    = ImVec4(0.24f, 0.55f, 0.36f, 1.00f);
    c[ImGuiCol_ButtonActive]     = ImVec4(0.14f, 0.36f, 0.23f, 1.00f);

    c[ImGuiCol_SliderGrab]       = ImVec4(0.32f, 0.72f, 0.46f, 1.00f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.42f, 0.82f, 0.55f, 1.00f);

    c[ImGuiCol_ScrollbarBg]      = ImVec4(0.09f, 0.21f, 0.14f, 1.00f);
    c[ImGuiCol_ScrollbarGrab]    = ImVec4(0.22f, 0.47f, 0.32f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.29f, 0.58f, 0.40f, 1.00f);

    c[ImGuiCol_TitleBg]          = ImVec4(0.09f, 0.22f, 0.15f, 1.00f);
    c[ImGuiCol_TitleBgActive]    = ImVec4(0.14f, 0.34f, 0.22f, 1.00f);
    c[ImGuiCol_ModalWindowDimBg] = ImVec4(0.04f, 0.11f, 0.07f, 0.65f);

    const char* rutas[] = {
        "C:\\Windows\\Fonts\\segoeui.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };
    bool cargada = false;
    for (size_t i = 0; i < sizeof(rutas) / sizeof(rutas[0]) && !cargada; i++) {
        if (archivoExiste(rutas[i]))
            cargada = (io.Fonts->AddFontFromFileTTF(rutas[i], 17.0f * escala) != NULL);
    }

    st.ScaleAllSizes(escala);
    if (!cargada) {
#if IMGUI_VERSION_NUM >= 19200
        st.FontScaleMain = 1.3f * escala;
#else
        io.FontGlobalScale = 1.3f * escala;
#endif
    }
}

// Utilidades
inline void InterfazArbol::registrar(CategoriaLog cat, const string& texto)
{
    EntradaLog e;
    e.cat = cat;
    e.texto = texto;
    log_.push_back(e);
    if (log_.size() > 300)
        log_.erase(log_.begin(), log_.begin() + 80);
    logBajar_ = 3;
}

inline void InterfazArbol::limpiarResaltado()
{
    resaltado_.clear();
}

inline void InterfazArbol::mostrarModal(const string& titulo, const string& texto,
                            const vector<string>& botonesModal,
                            function<void(int)> alElegir)
{
    Modal m;
    m.titulo = titulo;
    m.texto = texto;
    m.botones = botonesModal;
    m.alElegir = alElegir;
    modales_.push_back(m);
}

inline void InterfazArbol::aviso(const string& texto)
{
    registrar(LOG_SISTEMA, texto);
    estado_ = texto;
}

inline bool InterfazArbol::iniciar()
{
    if (ocupado_)
        return false;
    ocupado_ = true;
    return true;
}

inline void InterfazArbol::finalizar()
{
    ocupado_ = false;
    enfocarEntrada_ = true;
}

// Tiempo, layout y animacion
inline void InterfazArbol::esperar(float segundos, function<void()> f)
{
    espera_ = segundos;
    alEsperar_ = f;
    esperando_ = true;
}

inline void InterfazArbol::agregarFlechaRecta(const ImVec2& pInicio, const ImVec2& pFin)
{
    FlechaRectaAnim fr;
    fr.inicio = pInicio;
    fr.fin = pFin;
    fr.edad = 0.0f;
    fr.duracion = kDuracionFade;
    flechasRectas_.push_back(fr);
}

inline void InterfazArbol::agregarFlechasGiro(Nodo* pivote, const string& caso, int fe)
{
    if (pivote == NULL)
        return;

    map<int, ImVec2>::const_iterator itP = pos_.find(pivote->dato);
    if (itP == pos_.end())
        return;

    ImVec2 cp = aPantalla(itP->second);
    float rad = geo_.radio * 1.45f;

    if (caso == "II") {
        // Giro horario (derecha)
        FlechaGiroAnim fg;
        fg.centro = cp;
        fg.radio = rad;
        fg.angInicio = -2.5f;
        fg.angFin = -0.5f;
        fg.edad = 0.0f;
        fg.duracion = kDuracionFade * 1.25f;
        flechasGiros_.push_back(fg);
    } else if (caso == "DD") {
        // Giro antihorario (izquierda)
        FlechaGiroAnim fg;
        fg.centro = cp;
        fg.radio = rad;
        fg.angInicio = -0.6f;
        fg.angFin = -2.6f;
        fg.edad = 0.0f;
        fg.duracion = kDuracionFade * 1.25f;
        flechasGiros_.push_back(fg);
    } else {
        Nodo* hijo = (fe > 0) ? pivote->izquierdo : pivote->derecho;
        if (hijo != NULL) {
            map<int, ImVec2>::const_iterator itH = pos_.find(hijo->dato);
            if (itH != pos_.end()) {
                FlechaGiroAnim f1;
                f1.centro = aPantalla(itH->second);
                f1.radio = geo_.radio * 1.25f;
                if (caso == "ID") {
                    f1.angInicio = -0.6f;
                    f1.angFin = -2.6f;
                } else {
                    f1.angInicio = -2.5f;
                    f1.angFin = -0.5f;
                }
                f1.edad = 0.0f;
                f1.duracion = kDuracionFade * 1.15f;
                flechasGiros_.push_back(f1);
            }
        }

        FlechaGiroAnim f2;
        f2.centro = cp;
        f2.radio = rad;
        if (caso == "ID") {
            f2.angInicio = -2.5f;
            f2.angFin = -0.5f;
        } else {
            f2.angInicio = -0.6f;
            f2.angFin = -2.6f;
        }
        f2.edad = 0.0f;
        f2.duracion = kDuracionFade * 1.35f;
        flechasGiros_.push_back(f2);
    }
}

inline void InterfazArbol::actualizar(float dt)
{
    float vel = acotar(velocidadAnim_, 0.25f, 3.0f);
    float dtEsc = dt * vel;

    for (size_t i = 0; i < flechasRectas_.size();) {
        flechasRectas_[i].edad += dtEsc;
        if (flechasRectas_[i].edad >= flechasRectas_[i].duracion)
            flechasRectas_.erase(flechasRectas_.begin() + (ptrdiff_t)i);
        else
            ++i;
    }

    for (size_t i = 0; i < flechasGiros_.size();) {
        flechasGiros_[i].edad += dtEsc;
        if (flechasGiros_[i].edad >= flechasGiros_[i].duracion)
            flechasGiros_.erase(flechasGiros_.begin() + (ptrdiff_t)i);
        else
            ++i;
    }

    if (tNueva_ < 1.0f) {
        tNueva_ += dtEsc / 0.5f;
        if (tNueva_ > 1.0f)
            tNueva_ = 1.0f;
    }

    if (animando_) {
        animT_ += dtEsc / kBaseAnimacion;
        if (animT_ >= 1.0f) {
            animT_ = 1.0f;
            animando_ = false;
            desde_.clear();
            function<void()> f = alTerminarAnim_;
            alTerminarAnim_ = function<void()>();
            if (f)
                f();
        }
    }

    if (esperando_) {
        espera_ -= dtEsc;
        if (espera_ <= 0.0f) {
            esperando_ = false;
            function<void()> f = alEsperar_;
            alEsperar_ = function<void()>();
            if (f)
                f();
        }
    }
}

inline void InterfazArbol::asignarPosiciones(Nodo* n, int profundidad, int& indice, map<int, ImVec2>& salida)
{
    if (n == NULL)
        return;
    asignarPosiciones(n->izquierdo, profundidad + 1, indice, salida);
    salida[n->dato] = ImVec2((float)indice, (float)profundidad);
    indice++;
    asignarPosiciones(n->derecho, profundidad + 1, indice, salida);
}

inline int InterfazArbol::calcularInfo(Nodo* n)
{
    if (n == NULL)
        return -1;
    int hi = calcularInfo(n->izquierdo);
    int hd = calcularInfo(n->derecho);
    Info i;
    i.alt = (hi > hd ? hi : hd) + 1;
    i.fe = hi - hd;
    info_[n->dato] = i;
    return i.alt;
}

inline ImVec2 InterfazArbol::posActual(int clave) const
{
    map<int, ImVec2>::const_iterator d = pos_.find(clave);
    if (d == pos_.end())
        return ImVec2(0.0f, 0.0f);
    if (!animando_)
        return d->second;
    map<int, ImVec2>::const_iterator o = desde_.find(clave);
    if (o == desde_.end())
        return d->second;
    float t = easeOutCubic(acotar(animT_, 0.0f, 1.0f));
    return ImVec2(o->second.x + (d->second.x - o->second.x) * t,
                  o->second.y + (d->second.y - o->second.y) * t);
}

inline bool InterfazArbol::recalcularLayout(bool animar)
{
    map<int, ImVec2> origenPrevio;
    for (map<int, ImVec2>::const_iterator it = pos_.begin(); it != pos_.end(); ++it)
        origenPrevio[it->first] = posActual(it->first);

    map<int, ImVec2> nuevas;
    int indice = 0;
    asignarPosiciones(raiz_, 0, indice, nuevas);

    info_.clear();
    calcularInfo(raiz_);

    bool hayMovimiento = false;
    if (animar && !origenPrevio.empty()) {
        for (map<int, ImVec2>::const_iterator it = nuevas.begin(); it != nuevas.end(); ++it) {
            map<int, ImVec2>::const_iterator o = origenPrevio.find(it->first);
            if (o == origenPrevio.end())
                continue;
            float dx = it->second.x - o->second.x;
            float dy = it->second.y - o->second.y;
            if (fabs(dx) > 0.001f || fabs(dy) > 0.001f) {
                hayMovimiento = true;
                agregarFlechaRecta(aPantalla(o->second), aPantalla(it->second));
            }
        }
        pos_ = nuevas;
        if (hayMovimiento) {
            desde_ = origenPrevio;
            animT_ = 0.0f;
            animando_ = true;
        } else {
            desde_.clear();
            animT_ = 1.0f;
            animando_ = false;
        }
    } else {
        pos_ = nuevas;
        desde_.clear();
        animT_ = 1.0f;
        animando_ = false;
    }
    return hayMovimiento;
}

inline void InterfazArbol::animarA(function<void()> alTerminar)
{
    alTerminarAnim_ = function<void()>();
    if (recalcularLayout(true))
        alTerminarAnim_ = alTerminar;
    else
        esperar(0.3f, alTerminar);
}

// Camino / recorrido resaltado paso a paso
inline void InterfazArbol::reproducir(const vector<int>& orden, const string& titulo,
                          function<void()> alTerminar)
{
    limpiarResaltado();
    seq_ = orden;
    seqIdx_ = 0;
    seqTitulo_ = titulo;
    seqTexto_.clear();
    alTerminarSeq_ = alTerminar;
    pasoSecuencia();
}

inline void InterfazArbol::pasoSecuencia()
{
    if (seqIdx_ >= seq_.size()) {
        if (!seq_.empty())
            resaltado_[seq_.back()] = kColVisitado;
        function<void()> f = alTerminarSeq_;
        alTerminarSeq_ = function<void()>();
        if (f)
            f();
        return;
    }

    if (seqIdx_ > 0) {
        int prev = seq_[seqIdx_ - 1];
        int curr = seq_[seqIdx_];
        resaltado_[prev] = kColVisitado;
        map<int, ImVec2>::const_iterator itA = pos_.find(prev);
        map<int, ImVec2>::const_iterator itB = pos_.find(curr);
        if (itA != pos_.end() && itB != pos_.end())
            agregarFlechaRecta(aPantalla(itA->second), aPantalla(itB->second));
    }
    int clave = seq_[seqIdx_];
    resaltado_[clave] = kColActual;

    if (seqIdx_ > 0)
        seqTexto_ += " -> ";
    seqTexto_ += enTexto(clave);
    estado_ = seqTitulo_ + ": " + seqTexto_;
    seqIdx_++;

    esperar(kBasePausaPaso, [this]() { pasoSecuencia(); });
}

// Insertar
inline void InterfazArbol::insertar()
{
    if (ocupado_)
        return;

    vector<int> claves;
    string error;
    if (!validarClaves(entrada_, claves, error)) {
        aviso(error);
        return;
    }
    if (!iniciar())
        return;

    cola_ = claves;
    rechazados_.clear();
    limpiarResaltado();
    procesarCola();
}

inline void InterfazArbol::procesarCola()
{
    if (cola_.empty()) {
        if (!rechazados_.empty()) {
            string texto;
            for (size_t i = 0; i < rechazados_.size(); i++)
                texto += (i ? "\n" : "") + rechazados_[i];
            rechazados_.clear();
            mostrarModal("Claves omitidas", texto, botones("Aceptar"),
                         [this](int) { finalizar(); });
        } else {
            finalizar();
        }
        return;
    }

    int v = cola_.front();
    cola_.erase(cola_.begin());

    string error;
    if (!validarClaveNueva(raiz_, v, error)) {
        registrar(LOG_OPERACION, "Duplicado " + enTexto(v) + " omitido.");
        rechazados_.push_back("- " + enTexto(v) + ": duplicado.");
        limpiarResaltado();
        resaltado_[v] = kColDesbalance;
        estado_ = "Duplicado: " + enTexto(v);
        esperar(0.7f, [this]() { procesarCola(); });
        return;
    }

    ResultadoInsercion res;
    Nodo* nueva = ::insertar(raiz_, v, limite_ - 1, res);

    if (res.excedeNiveles) {
        registrar(LOG_OPERACION, "Limite (" + enTexto(limite_) + ") excedido en " + enTexto(v) + ".");
        rechazados_.push_back("- " + enTexto(v) + ": excede niveles.");
        estado_ = "Limite excedido: " + enTexto(v);
        esperar(0.7f, [this]() { procesarCola(); });
        return;
    }

    raiz_ = nueva;
    registrar(LOG_OPERACION, "Ins " + enTexto(v) + ": " + unir(res.camino, "->"));
    recalcularLayout(true);
    claveNueva_ = v;
    tNueva_ = 0.0f;

    reproducir(res.camino, "Insertar " + enTexto(v), [this, v]() {
        resaltado_[v] = kColVerdeExito;
        estado_ = "Insertado " + enTexto(v) + ".";
        despuesDeCambio([this]() { procesarCola(); });
    });
}

// Eliminar
inline void InterfazArbol::eliminar()
{
    if (ocupado_)
        return;
    int v = 0;
    string error;
    if (!validarUnaClave(entrada_, v, error) || !validarArbolNoVacio(raiz_, error)) {
        aviso(error);
        return;
    }

    bool encontrado = false;
    vector<int> camino = buscarBinaria(raiz_, v, encontrado);
    if (!iniciar())
        return;
    registrar(LOG_OPERACION, "Elim " + enTexto(v) + ": " + unir(camino, "->"));

    reproducir(camino, "Eliminar " + enTexto(v), [this, v, encontrado]() {
        if (!encontrado) {
            registrar(LOG_OPERACION, "No existe " + enTexto(v) + ".");
            estado_ = "No existe " + enTexto(v) + ".";
            limpiarResaltado();
            finalizar();
            return;
        }

        resaltado_[v] = kColDesbalance;
        Nodo* nodo = buscarNodo(raiz_, v);
        if (tieneDosHijos(nodo)) {
            mostrarModal("Reemplazo de nodo " + enTexto(v),
                         "Tiene dos hijos. Elija reemplazo:",
                         botones("Sucesor", "Predecesor", "Cancelar"),
                         [this, v](int opcion) {
                if (opcion >= 2) {
                    registrar(LOG_OPERACION, "Cancelado " + enTexto(v) + ".");
                    limpiarResaltado();
                    finalizar();
                    return;
                }
                realizarEliminacion(v, opcion == 1,
                                    opcion == 1 ? "predecesor" : "sucesor");
            });
        } else {
            realizarEliminacion(v, false, "hoja/1 hijo");
        }
    });
}

inline void InterfazArbol::realizarEliminacion(int clave, bool usarPredecesor, const string& metodo)
{
    raiz_ = ::eliminar(raiz_, clave, usarPredecesor);
    registrar(LOG_OPERACION, "Eliminado " + enTexto(clave) + " (" + metodo + ").");
    estado_ = "Eliminado " + enTexto(clave) + ".";
    limpiarResaltado();
    animarA([this]() {
        despuesDeCambio([this]() { finalizar(); });
    });
}

// Buscar y recorrer
inline void InterfazArbol::buscar(int metodo)
{
    if (ocupado_)
        return;
    int v = 0;
    string error;
    if (!validarUnaClave(entrada_, v, error) || !validarArbolNoVacio(raiz_, error)) {
        aviso(error);
        return;
    }

    bool encontrado = false;
    vector<int> orden;
    string nombre;
    if (metodo == 1) {
        orden = buscarAnchura(raiz_, v, encontrado);
        nombre = "BFS";
    } else if (metodo == 2) {
        orden = buscarProfundidad(raiz_, v, encontrado);
        nombre = "DFS";
    } else {
        orden = buscarBinaria(raiz_, v, encontrado);
        nombre = "BST";
    }

    if (!iniciar())
        return;
    registrar(LOG_OPERACION, nombre + " " + enTexto(v) + ": " + unir(orden, "->"));

    reproducir(orden, nombre + " " + enTexto(v), [this, v, encontrado, nombre]() {
        string texto;
        if (encontrado) {
            resaltado_[v] = kColVerdeExito;
            texto = nombre + ": hallado " + enTexto(v) + ".";
        } else {
            texto = nombre + ": no hallado " + enTexto(v) + ".";
        }
        estado_ = texto;
        registrar(LOG_OPERACION, texto);
        finalizar();
    });
}

inline void InterfazArbol::recorrer(int tipo)
{
    if (ocupado_)
        return;
    string error;
    if (!validarArbolNoVacio(raiz_, error)) {
        aviso(error);
        return;
    }

    vector<int> orden;
    string nombre;
    if (tipo == 1) {
        inorden(raiz_, orden);
        nombre = "Inorden";
    } else if (tipo == 2) {
        postorden(raiz_, orden);
        nombre = "Postorden";
    } else {
        preorden(raiz_, orden);
        nombre = "Preorden";
    }

    if (!iniciar())
        return;
    string resultado = unir(orden, " ");
    reproducir(orden, nombre, [this, nombre, resultado]() {
        estado_ = nombre + ": " + resultado;
        registrar(LOG_OPERACION, nombre + ": " + resultado);
        finalizar();
    });
}

// Balanceo (siempre con confirmacion del usuario)
inline void InterfazArbol::despuesDeCambio(function<void()> continuar)
{
    vector<Desbalance> lista;
    listarDesbalanceados(raiz_, lista);
    if (lista.empty()) {
        if (continuar)
            continuar();
        return;
    }

    string detalle;
    for (size_t i = 0; i < lista.size(); i++) {
        detalle += "- Nodo " + enTexto(lista[i].clave) + " (FE " + conSigno(lista[i].fe)
                   + ", " + describirCasoCorto(lista[i].caso) + ")\n";
    }
    registrar(LOG_BALANCEO, "Desbalance detectado (" + enTexto((int)lista.size()) + " nodo(s)).");
    estado_ = "Arbol desbalanceado.";

    mostrarModal("Arbol desbalanceado",
                 "Nodos fuera de rango AVL (|FE| <= 1):\n\n" + detalle
                 + "\nDesea balancear ahora?",
                 botones("Balancear", "Dejar asi"),
                 [this, continuar](int opcion) {
        if (opcion == 0) {
            balancearTodo(continuar);
        } else {
            registrar(LOG_BALANCEO, "Balanceo pospuesto.");
            estado_ = "Sin balancear.";
            if (continuar)
                continuar();
        }
    });
}

inline void InterfazArbol::balancearManual()
{
    if (ocupado_)
        return;
    if (primerDesbalanceado(raiz_) == NULL) {
        aviso("Arbol ya equilibrado.");
        return;
    }
    if (!iniciar())
        return;
    limpiarResaltado();
    balancearTodo([this]() { finalizar(); });
}

inline void InterfazArbol::balancearTodo(function<void()> continuar)
{
    continuacion_ = continuar;
    pasosBalanceo_ = 0;
    siguienteGiro();
}

inline void InterfazArbol::siguienteGiro()
{
    Nodo* pivote = primerDesbalanceado(raiz_);
    if (pivote == NULL) {
        terminarBalanceo();
        return;
    }
    if (pasosBalanceo_ >= 500) {
        registrar(LOG_BALANCEO, "Limite de giros alcanzado.");
        terminarBalanceo();
        return;
    }
    pasosBalanceo_++;

    string caso = casoDesbalance(pivote);
    int fe = factorEquilibrio(pivote);
    string texto = "Giro #" + enTexto(pasosBalanceo_) + " en " + enTexto(pivote->dato)
                   + " [" + describirCasoCorto(caso) + "]";

    limpiarResaltado();
    resaltado_[pivote->dato] = kColPivote;
    Nodo* hijo = (fe > 0) ? pivote->izquierdo : pivote->derecho;
    if (hijo != NULL) {
        resaltado_[hijo->dato] = kColAzulGiro;
        if (caso == "ID" && hijo->derecho != NULL)
            resaltado_[hijo->derecho->dato] = kColAzulGiro;
        if (caso == "DI" && hijo->izquierdo != NULL)
            resaltado_[hijo->izquierdo->dato] = kColAzulGiro;
    }

    agregarFlechasGiro(pivote, caso, fe);
    registrar(LOG_BALANCEO, texto);
    estado_ = texto;
    esperar(1.25f, [this]() { aplicarGiro(); });
}

inline void InterfazArbol::aplicarGiro()
{
    Giro giro;
    raiz_ = balancearUnPaso(raiz_, giro);
    if (!giro.hay) {
        terminarBalanceo();
        return;
    }
    animarA([this]() {
        limpiarResaltado();
        esperar(0.4f, [this]() { siguienteGiro(); });
    });
}

inline void InterfazArbol::terminarBalanceo()
{
    limpiarResaltado();
    recalcularLayout(false);
    if (pasosBalanceo_ > 0) {
        string texto = "Balanceado (" + enTexto(pasosBalanceo_) + " giro(s)).";
        registrar(LOG_BALANCEO, texto);
        estado_ = texto;
    }
    function<void()> f = continuacion_;
    continuacion_ = function<void()>();
    if (f)
        f();
}

// Acciones de menu y panel
inline void InterfazArbol::limpiarArbol()
{
    if (ocupado_)
        return;
    liberar(raiz_);
    raiz_ = NULL;
    pos_.clear();
    desde_.clear();
    info_.clear();
    flechasRectas_.clear();
    flechasGiros_.clear();
    limpiarResaltado();
    estado_ = "Arbol vaciado.";
    registrar(LOG_SISTEMA, "Arbol vaciado.");
}

inline void InterfazArbol::cambiarLimite(int nuevo)
{
    if (ocupado_)
        return;
    string error;
    if (!validarNiveles(nuevo, raiz_, error)) {
        aviso(error);
        return;
    }
    limite_ = nuevo;
    estado_ = "Limite: " + enTexto(limite_) + " niveles.";
    registrar(LOG_SISTEMA, "Limite fijado en " + enTexto(limite_) + " niveles.");
}

inline void InterfazArbol::mostrarAyuda()
{
    mostrarModal("Guia rapida",
                 "- Claves: enteros entre -999 y 9999.\n"
                 "- Flechas rectas: camino y desplazamiento.\n"
                 "- Flechas curvas: rotaciones AVL.\n"
                 "- Velocidad: ajusta la rapidez de animacion.",
                 botones("Cerrar"), function<void(int)>());
}

// Geometria y dibujo
inline ImVec2 InterfazArbol::aPantalla(const ImVec2& p) const
{
    return ImVec2(geo_.x0 + p.x * geo_.sepX, geo_.y0 + p.y * geo_.sepY);
}

inline void InterfazArbol::dibujarMenu()
{
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Arbol")) {
            if (ImGui::MenuItem("Balancear ahora", NULL, false, !ocupado_))
                balancearManual();
            if (ImGui::MenuItem("Limpiar arbol", NULL, false, !ocupado_))
                limpiarArbol();
            ImGui::Separator();
            if (ImGui::MenuItem("Salir", NULL, false, !ocupado_))
                salir_ = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Niveles maximos")) {
            for (int n = NIVELES_MIN; n <= NIVELES_MAX; n++) {
                char etiqueta[32];
                snprintf(etiqueta, sizeof(etiqueta), "%d niveles", n);
                bool marcado = (limite_ == n);
                if (ImGui::MenuItem(etiqueta, NULL, marcado, !ocupado_))
                    cambiarLimite(n);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Ayuda")) {
            if (ImGui::MenuItem("Guia rapida"))
                mostrarAyuda();
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

inline void InterfazArbol::dibujarPanel()
{
    ImGui::BeginDisabled(ocupado_);

    ImGui::TextUnformatted("Claves");
    if (enfocarEntrada_) {
        ImGui::SetKeyboardFocusHere();
        enfocarEntrada_ = false;
    }
    bool enter = ImGui::InputText("##claves", entrada_, sizeof(entrada_),
                                 ImGuiInputTextFlags_EnterReturnsTrue);
    if (enter)
        insertar();

    if (ImGui::Button("Insertar", ImVec2(-1.0f, 0.0f)))
        insertar();
    if (ImGui::Button("Eliminar", ImVec2(-1.0f, 0.0f)))
        eliminar();

    ImGui::Separator();
    ImGui::TextUnformatted("Busqueda");
    const char* metodosBusq[] = { "Binaria (BST)", "Anchura (BFS)", "Profundidad (DFS)" };
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::Combo("##busq", &comboBusqueda_, metodosBusq, 3);
    if (ImGui::Button("Buscar", ImVec2(-1.0f, 0.0f)))
        buscar(comboBusqueda_);

    ImGui::Separator();
    ImGui::TextUnformatted("Recorridos");
    const char* tiposRec[] = { "Preorden (RID)", "Inorden (IRD)", "Postorden (IDR)" };
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::Combo("##rec", &comboRecorrido_, tiposRec, 3);
    if (ImGui::Button("Recorrer", ImVec2(-1.0f, 0.0f)))
        recorrer(comboRecorrido_);

    ImGui::Separator();
    if (ImGui::Button("Balancear ahora", ImVec2(-1.0f, 0.0f)))
        balancearManual();

    ImGui::EndDisabled();

    ImGui::Separator();
    ImGui::Text("Velocidad: %.2fx", velocidadAnim_);
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::SliderFloat("##vel", &velocidadAnim_, 0.25f, 3.0f, "%.2fx");
    if (ImGui::SmallButton("Normal (1.0x)"))
        velocidadAnim_ = 1.0f;

    ImGui::Separator();
    ImGui::Text("Nodos: %d  |  Alt: %d  |  Lim: %d",
                contarNodos(raiz_), altura(raiz_), limite_);
    ImGui::TextWrapped("%s", estado_.c_str());

    // Registro dividido por secciones y colores
    ImGui::Separator();
    ImGui::TextUnformatted("Registro");
    ImGui::BeginChild("##registro", ImVec2(0.0f, 0.0f), true);

    const char* secciones[] = { "SISTEMA", "OPERACIONES", "BALANCEO AVL" };
    ImU32 coloresSec[] = {
        IM_COL32(167, 243, 208, 255),
        IM_COL32(110, 231, 183, 255),
        IM_COL32(52,  211, 153, 255)
    };

    for (int s = 0; s < 3; s++) {
        ImGui::PushStyleColor(ImGuiCol_Text, coloresSec[s]);
        ImGui::Text("--- %s ---", secciones[s]);
        ImGui::PopStyleColor();

        bool hayEnSec = false;
        for (size_t i = 0; i < log_.size(); i++) {
            if ((int)log_[i].cat == s) {
                hayEnSec = true;
                ImGui::PushStyleColor(ImGuiCol_Text, coloresSec[s]);
                ImGui::TextWrapped("%s", log_[i].texto.c_str());
                ImGui::PopStyleColor();
            }
        }
        if (!hayEnSec) {
            ImGui::TextDisabled("  (sin eventos)");
        }
        if (s < 2)
            ImGui::Spacing();
    }

    if (logBajar_ > 0) {
        ImGui::SetScrollHereY(1.0f);
        logBajar_--;
    }
    ImGui::EndChild();
}

inline void InterfazArbol::dibujarAristas(ImDrawList* dl, Nodo* n)
{
    if (n == NULL)
        return;

    ImVec2 pa = aPantalla(posActual(n->dato));
    Nodo* hijos[2] = { n->izquierdo, n->derecho };

    for (int i = 0; i < 2; i++) {
        if (hijos[i] == NULL)
            continue;
        ImVec2 pb = aPantalla(posActual(hijos[i]->dato));
        ImVec2 dir(pb.x - pa.x, pb.y - pa.y);
        float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
        if (len > 0.001f) {
            ImVec2 u(dir.x / len, dir.y / len);
            ImVec2 ini(pa.x + u.x * geo_.radio, pa.y + u.y * geo_.radio);
            ImVec2 fin(pb.x - u.x * geo_.radio, pb.y - u.y * geo_.radio);

            bool resA = (resaltado_.find(n->dato) != resaltado_.end());
            bool resB = (resaltado_.find(hijos[i]->dato) != resaltado_.end());
            ImU32 col = (resA && resB) ? kColAristaRes : kColArista;
            float grosor = (resA && resB) ? 3.0f : 2.0f;
            dl->AddLine(ini, fin, col, grosor);
        }
        dibujarAristas(dl, hijos[i]);
    }
}

inline void InterfazArbol::dibujarNodos(ImDrawList* dl, Nodo* n)
{
    if (n == NULL)
        return;

    ImVec2 p = aPantalla(posActual(n->dato));
    map<int, Info>::const_iterator itInfo = info_.find(n->dato);
    int fe = (itInfo != info_.end()) ? itInfo->second.fe : 0;
    bool desbal = (fe < -1 || fe > 1);

    ImU32 relleno = desbal ? kColDesbalance : kColRelleno;
    ImU32 borde = kColBorde;

    map<int, ImU32>::const_iterator itRes = resaltado_.find(n->dato);
    if (itRes != resaltado_.end())
        relleno = itRes->second;

    float radio = geo_.radio;
    if (n->dato == claveNueva_ && tNueva_ < 1.0f) {
        float pulso = sinf(tNueva_ * 3.14159265f) * 0.14f;
        radio *= (1.0f + pulso);
    }

    dl->AddCircleFilled(p, radio, relleno, 32);
    dl->AddCircle(p, radio, borde, 32, 2.2f);

    string txtClave = enTexto(n->dato);
    ImVec2 tamC = ImGui::CalcTextSize(txtClave.c_str());
    dl->AddText(ImVec2(p.x - tamC.x * 0.5f, p.y - tamC.y * 0.5f - geo_.em * 0.12f),
                kColTexto, txtClave.c_str());

    string txtFE = "FE:" + conSigno(fe);
    ImVec2 tamF = ImGui::CalcTextSize(txtFE.c_str());
    dl->AddText(ImVec2(p.x - tamF.x * 0.5f, p.y + radio + 3.0f),
                kColTextoFE, txtFE.c_str());

    dibujarNodos(dl, n->izquierdo);
    dibujarNodos(dl, n->derecho);
}

inline void InterfazArbol::dibujarFlechaRecta(ImDrawList* dl, ImVec2 a, ImVec2 b,
                                             ImU32 col, float grosor) const
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrtf(dx * dx + dy * dy);
    if (len < 4.0f)
        return;

    float ux = dx / len;
    float uy = dy / len;
    float recorte = geo_.radio * 0.65f;
    if (len > recorte * 2.2f) {
        a.x += ux * recorte;
        a.y += uy * recorte;
        b.x -= ux * recorte;
        b.y -= uy * recorte;
        dx = b.x - a.x;
        dy = b.y - a.y;
        len = sqrtf(dx * dx + dy * dy);
        if (len < 3.0f)
            return;
        ux = dx / len;
        uy = dy / len;
    }

    dl->AddLine(a, b, col, grosor);

    float tamCabeza = acotar(geo_.em * 0.65f, 7.0f, 12.0f);
    float ang = atan2f(uy, ux);
    float a1 = ang + 2.60f;
    float a2 = ang - 2.60f;
    ImVec2 p1(b.x + cosf(a1) * tamCabeza, b.y + sinf(a1) * tamCabeza);
    ImVec2 p2(b.x + cosf(a2) * tamCabeza, b.y + sinf(a2) * tamCabeza);
    dl->AddTriangleFilled(b, p1, p2, col);
}

inline void InterfazArbol::dibujarFlechaSemicircular(ImDrawList* dl, ImVec2 centro, float radio,
                                                    float a0, float a1, ImU32 col, float grosor) const
{
    const int segs = 24;
    ImVec2 prev;
    for (int i = 0; i <= segs; i++) {
        float t = (float)i / (float)segs;
        float ang = a0 + (a1 - a0) * t;
        ImVec2 pt(centro.x + cosf(ang) * radio, centro.y + sinf(ang) * radio);
        if (i > 0)
            dl->AddLine(prev, pt, col, grosor);
        prev = pt;
    }

    float angFin = a1;
    ImVec2 punta(centro.x + cosf(angFin) * radio, centro.y + sinf(angFin) * radio);
    float dirTang = angFin + ((a1 >= a0) ? 1.5707963f : -1.5707963f);
    float tamCabeza = acotar(geo_.em * 0.65f, 7.0f, 12.0f);
    ImVec2 p1(punta.x - cosf(dirTang - 0.45f) * tamCabeza,
              punta.y - sinf(dirTang - 0.45f) * tamCabeza);
    ImVec2 p2(punta.x - cosf(dirTang + 0.45f) * tamCabeza,
              punta.y - sinf(dirTang + 0.45f) * tamCabeza);
    dl->AddTriangleFilled(punta, p1, p2, col);
}

inline void InterfazArbol::dibujarFlechasAnimadas(ImDrawList* dl)
{
    for (size_t i = 0; i < flechasRectas_.size(); i++) {
        const FlechaRectaAnim& f = flechasRectas_[i];
        float alfa = 1.0f - acotar(f.edad / f.duracion, 0.0f, 1.0f);
        dibujarFlechaRecta(dl, f.inicio, f.fin, conAlfa(kColFlechaRecta, alfa), 2.5f);
    }

    for (size_t i = 0; i < flechasGiros_.size(); i++) {
        const FlechaGiroAnim& g = flechasGiros_[i];
        float alfa = 1.0f - acotar(g.edad / g.duracion, 0.0f, 1.0f);
        dibujarFlechaSemicircular(dl, g.centro, g.radio, g.angInicio, g.angFin,
                                   conAlfa(kColFlechaGiro, alfa), 2.8f);
    }
}

inline void InterfazArbol::dibujarLienzo()
{
    ImVec2 posIni = ImGui::GetCursorScreenPos();
    ImVec2 tam = ImGui::GetContentRegionAvail();
    if (tam.x < 10.0f) tam.x = 10.0f;
    if (tam.y < 10.0f) tam.y = 10.0f;

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->PushClipRect(posIni, ImVec2(posIni.x + tam.x, posIni.y + tam.y), true);

    // Area del arbol en blanco puro
    dl->AddRectFilled(posIni, ImVec2(posIni.x + tam.x, posIni.y + tam.y), kColLienzoBlanco);

    geo_.em = ImGui::GetFontSize();
    int nNodos = contarNodos(raiz_);
    int cols = (nNodos > 1) ? nNodos : 1;
    int filas = (limite_ > 1) ? limite_ : 1;

    float margenX = geo_.em * 3.0f;
    float margenTop = geo_.em * 3.0f;
    float margenBot = geo_.em * 2.5f;

    float utilX = tam.x - margenX * 2.0f;
    float utilY = tam.y - margenTop - margenBot;
    if (utilX < 40.0f) utilX = 40.0f;
    if (utilY < 40.0f) utilY = 40.0f;

    geo_.sepX = (cols > 1) ? (utilX / (float)(cols - 1)) : 0.0f;
    geo_.sepY = (filas > 1) ? (utilY / (float)(filas - 1)) : 0.0f;

    float sepMin = (geo_.sepX > 0.0f && geo_.sepX < geo_.sepY) ? geo_.sepX : geo_.sepY;
    float rPorSep = sepMin * 0.34f;
    float rPorEm = geo_.em * 1.45f;
    geo_.radio = acotar(rPorSep < rPorEm ? rPorSep : rPorEm, 12.0f, 28.0f);

    if (cols == 1)
        geo_.x0 = posIni.x + tam.x * 0.5f;
    else
        geo_.x0 = posIni.x + margenX;
    geo_.y0 = posIni.y + margenTop;

    // Guias de niveles discretas en verde suave sobre blanco
    for (int lv = 0; lv < limite_; lv++) {
        float yLv = geo_.y0 + (float)lv * geo_.sepY;
        dl->AddLine(ImVec2(posIni.x + 8.0f, yLv),
                    ImVec2(posIni.x + tam.x - 8.0f, yLv), kColGuiaVerde, 1.0f);
        char etq[24];
        snprintf(etq, sizeof(etq), "N%d", lv);
        dl->AddText(ImVec2(posIni.x + 12.0f, yLv - geo_.em * 0.5f), kColTextoGuiaVerde, etq);
    }

    if (raiz_ == NULL) {
        const char* msg = "Arbol vacio";
        ImVec2 tm = ImGui::CalcTextSize(msg);
        dl->AddText(ImVec2(posIni.x + (tam.x - tm.x) * 0.5f,
                           posIni.y + (tam.y - tm.y) * 0.5f),
                    kColTextoGuiaVerde, msg);
    } else {
        dibujarAristas(dl, raiz_);
        dibujarNodos(dl, raiz_);
    }

    dibujarFlechasAnimadas(dl);
    dl->PopClipRect();
    ImGui::Dummy(tam);
}

inline void InterfazArbol::dibujarModales()
{
    if (modales_.empty())
        return;

    Modal& actual = modales_.front();
    if (!popupAbierto_) {
        ImGui::OpenPopup(actual.titulo.c_str());
        popupAbierto_ = true;
    }

    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(),
                           ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(actual.titulo.c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextUnformatted(actual.texto.c_str());
        ImGui::Spacing();

        for (size_t i = 0; i < actual.botones.size(); i++) {
            if (i > 0)
                ImGui::SameLine();
            if (ImGui::Button(actual.botones[i].c_str())) {
                function<void(int)> cb = actual.alElegir;
                int elegida = (int)i;
                modales_.pop_front();
                popupAbierto_ = false;
                ImGui::CloseCurrentPopup();
                if (cb)
                    cb(elegida);
                break;
            }
        }
        ImGui::EndPopup();
    }
}

inline void InterfazArbol::dibujar()
{
    ImGuiIO& io = ImGui::GetIO();
    actualizar(io.DeltaTime);

    dibujarMenu();

    float yTop = ImGui::GetFrameHeight();
    ImGui::SetNextWindowPos(ImVec2(0.0f, yTop));
    ImGui::SetNextWindowSize(ImVec2(io.DisplaySize.x, io.DisplaySize.y - yTop));
    ImGui::Begin("##principal", NULL,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                 ImGuiWindowFlags_NoBringToFrontOnFocus);

    float anchoPanel = acotar(io.DisplaySize.x * 0.27f, 240.0f, 360.0f);
    ImGui::BeginChild("##panel_izq", ImVec2(anchoPanel, 0.0f), true);
    dibujarPanel();
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("##lienzo_der", ImVec2(0.0f, 0.0f), true,
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    dibujarLienzo();
    ImGui::EndChild();

    dibujarModales();
    ImGui::End();
}

#endif
