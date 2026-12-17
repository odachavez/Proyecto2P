#include "backend.h"
#include "interfaz.h"

int main(int, char**) {
    float escala = 1.0f;
    if (!crearVentana(escala))
        return 1;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    InterfazArbol::configurarImGui(escala);
    iniciarBackends();

    {
        InterfazArbol interfaz;
        while (ventanaAbierta() && !interfaz.debeSalir()) {
            if (!comenzarCuadro())
                continue;
            interfaz.dibujar();
            terminarCuadro();
        }
    }

    cerrarBackends();
    ImGui::DestroyContext();
    cerrarVentana();
    return 0;
}
