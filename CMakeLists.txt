cmake_minimum_required(VERSION 3.16)
project(ProyectoArboles LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

option(ARBOL_FORZAR_GLFW "Usar GLFW tambien en 32 bits" OFF)
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4 AND NOT ARBOL_FORZAR_GLFW)
    set(USAR_WIN32 ON)
else()
    set(USAR_WIN32 OFF)
endif()

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/imgui)

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)

if(USAR_WIN32)
    target_sources(imgui PRIVATE ${IMGUI_DIR}/backends/imgui_impl_win32.cpp)
    target_link_libraries(imgui PUBLIC opengl32 gdi32 imm32 dwmapi)
else()
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
    add_subdirectory(libs/glfw)
    find_package(OpenGL REQUIRED)
    target_sources(imgui PRIVATE ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp)
    target_link_libraries(imgui PUBLIC glfw OpenGL::GL)
endif()

add_executable(ArbolAVL
    main.cpp
    nodo.h
    operaciones_arbol.h
    validacion.h
    interfaz.h
    backend.h
)
target_include_directories(ArbolAVL PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ArbolAVL PRIVATE imgui)

if(USAR_WIN32)
    target_compile_definitions(ArbolAVL PRIVATE ARBOL_FORZAR_WIN32)
else()
    target_compile_definitions(ArbolAVL PRIVATE ARBOL_FORZAR_GLFW)
endif()

if(WIN32)
    if(MSVC)
        target_compile_options(ArbolAVL PRIVATE /utf-8)
        set_target_properties(ArbolAVL PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
    else()
        target_link_options(ArbolAVL PRIVATE -mwindows -static)
    endif()
endif()
