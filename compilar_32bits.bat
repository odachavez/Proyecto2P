@echo off
REM MinGW de 32 bits (Dev-C++ / TDM-GCC / Code::Blocks): Win32 + WGL, sin GLFW
set IMGUI=libs\imgui

g++ -std=c++11 -O2 -DARBOL_FORZAR_WIN32 -DIMGUI_IMPL_WIN32_DISABLE_GAMEPAD ^
    -I. -I%IMGUI% -I%IMGUI%\backends ^
    main.cpp ^
    %IMGUI%\imgui.cpp %IMGUI%\imgui_draw.cpp %IMGUI%\imgui_tables.cpp %IMGUI%\imgui_widgets.cpp ^
    %IMGUI%\backends\imgui_impl_win32.cpp %IMGUI%\backends\imgui_impl_opengl3.cpp ^
    -o ArbolAVL.exe -static -mwindows -lopengl32 -lgdi32 -ldwmapi -limm32

if errorlevel 1 (
    echo ERROR de compilacion.
) else (
    echo Listo: ArbolAVL.exe
)
pause
