#ifndef BACKEND_H
#define BACKEND_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <GL/gl.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_win32.h"

#ifdef _MSC_VER
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "gdi32.lib")
#endif

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static const wchar_t* TITULO_VENTANA = L"Arbol binario de busqueda / AVL - Estructura de Datos";
static const int ANCHO_BASE = 1280;
static const int ALTO_BASE = 780;

static HWND        g_hwnd = NULL;
static HDC         g_hDC = NULL;
static HGLRC       g_hRC = NULL;
static WNDCLASSEXW g_clase;
static bool        g_cerrar = false;

typedef BOOL (WINAPI *FuncionSwapInterval)(int);

static LRESULT WINAPI procesarMensajes(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return TRUE;

    if (msg == WM_SYSCOMMAND && (wParam & 0xfff0) == SC_KEYMENU)
        return 0;
    if (msg == WM_DESTROY) {
        g_cerrar = true;
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}

inline bool crearVentana(float& escala) {
    ImGui_ImplWin32_EnableDpiAwareness();
    POINT origen = { 0, 0 };
    escala = ImGui_ImplWin32_GetDpiScaleForMonitor(::MonitorFromPoint(origen, MONITOR_DEFAULTTOPRIMARY));
    if (escala < 1.0f)
        escala = 1.0f;

    ZeroMemory(&g_clase, sizeof(g_clase));
    g_clase.cbSize = sizeof(g_clase);
    g_clase.style = CS_OWNDC;
    g_clase.lpfnWndProc = procesarMensajes;
    g_clase.hInstance = ::GetModuleHandleW(NULL);
    g_clase.hCursor = ::LoadCursor(NULL, IDC_ARROW);
    g_clase.lpszClassName = L"ArbolAVLImGui";
    ::RegisterClassExW(&g_clase);

    g_hwnd = ::CreateWindowW(g_clase.lpszClassName, TITULO_VENTANA,
                             WS_OVERLAPPEDWINDOW, 100, 60,
                             (int)(ANCHO_BASE * escala), (int)(ALTO_BASE * escala),
                             NULL, NULL, g_clase.hInstance, NULL);
    if (!g_hwnd)
        return false;

    g_hDC = ::GetDC(g_hwnd);
    PIXELFORMATDESCRIPTOR pfd;
    ZeroMemory(&pfd, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;

    int formato = ::ChoosePixelFormat(g_hDC, &pfd);
    if (!formato || !::SetPixelFormat(g_hDC, formato, &pfd))
        return false;

    g_hRC = wglCreateContext(g_hDC);
    if (!g_hRC || !wglMakeCurrent(g_hDC, g_hRC))
        return false;

    FuncionSwapInterval swapInterval = (FuncionSwapInterval)wglGetProcAddress("wglSwapIntervalEXT");
    if (swapInterval)
        swapInterval(1);

    ::ShowWindow(g_hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(g_hwnd);
    return true;
}

inline void iniciarBackends() {
    ImGui_ImplWin32_InitForOpenGL(g_hwnd);
    ImGui_ImplOpenGL3_Init();
}

inline bool ventanaAbierta() {
    return !g_cerrar;
}

inline bool comenzarCuadro() {
    MSG msg;
    while (::PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
        ::TranslateMessage(&msg);
        ::DispatchMessage(&msg);
        if (msg.message == WM_QUIT)
            g_cerrar = true;
    }
    if (g_cerrar)
        return false;
    if (::IsIconic(g_hwnd)) {
        ::Sleep(20);
        return false;
    }
    ImGui_ImplWin32_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();
    return true;
}

inline void terminarCuadro() {
    ImGui::Render();
    RECT rc;
    ::GetClientRect(g_hwnd, &rc);
    glViewport(0, 0, rc.right - rc.left, rc.bottom - rc.top);
    glClearColor(0.11f, 0.24f, 0.17f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    ::SwapBuffers(g_hDC);
}

inline void cerrarBackends() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplWin32_Shutdown();
}

inline void cerrarVentana() {
    wglMakeCurrent(NULL, NULL);
    if (g_hRC)
        wglDeleteContext(g_hRC);
    if (g_hDC)
        ::ReleaseDC(g_hwnd, g_hDC);
    if (g_hwnd)
        ::DestroyWindow(g_hwnd);
    ::UnregisterClassW(g_clase.lpszClassName, g_clase.hInstance);
}

#endif
