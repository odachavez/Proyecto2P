# AVL Visualizer (Visualizador Árboles AVL)

[![Proyecto](https://img.shields.io/badge/Proyecto-%C3%81rboles%20AVL-198754.svg)]()
[![Lenguaje](https://img.shields.io/badge/C%2B%2B-17-00599C.svg?logo=c%2B%2B&logoColor=white)]()
[![IDE](https://img.shields.io/badge/IDE-Code%3A%3ABlocks%20%7C%20MinGW-2EA44F.svg)]()
[![Interfaz](https://img.shields.io/badge/UI-Dear%20ImGui%20%2B%20OpenGL3-1A73E8.svg)]()
[![Gráficos](https://img.shields.io/badge/Gr%C3%A1ficos-GLFW-8A2BE2.svg)]()
[![Estructura](https://img.shields.io/badge/Estructura-%C3%81rbol%20Binario%20AVL-198754.svg)]()

Aplicación de escritorio desarrollada en C++ para construir, explorar y visualizar árboles binarios de búsqueda AVL. El programa permite insertar y eliminar claves, buscar valores, mostrar recorridos, consultar factores de equilibrio y ejecutar el balanceo mediante rotaciones.

La interfaz gráfica está construida con **Dear ImGui**, **GLFW** y **OpenGL**. El proyecto está preparado para abrirse y compilarse desde Code::Blocks (`AVL_Visualizer.cbp`) en Windows de 64 bits con GNU GCC/MinGW-w64.

## Integrantes del Equipo:
  * Odalys Chavez
  * Katrina Mendoza
  * Mateo Soto


## Funcionalidades principales

- Insertar una clave o un conjunto de claves enteras.
- Rechazar claves duplicadas.
- Configurar el número máximo de niveles del árbol.
- Visualizar el camino seguido durante inserciones, búsquedas y eliminaciones.
- Buscar por profundidad (DFS) o por anchura (BFS).
- Mostrar recorridos preorden, inorden y posorden.
- Eliminar utilizando el sucesor (menor de los mayores) o el predecesor (mayor de los menores).
- Consultar los factores de equilibrio de los nodos.
- Detectar estados de desbalance y ejecutar el balanceo AVL.
- Visualizar los pasos y tipos de rotación durante el balanceo.
- Ajustar la velocidad de las animaciones.
- Consultar el historial de operaciones y limpiar el árbol.

## Estructura del proyecto

```text
Proyecto2P/
│
├── AVL/
│   ├── arbol_avl.cpp
│   ├── arbol_avl.h
│   ├── estructuras_aux.h
│   ├── listas.h
│   ├── nodo.h
│   └── resultados.h
│
├── interfaz/
│   ├── interfaz_avl.cpp
│   └── interfaz_avl.h
│
├── external/
│   └── README.md
│
├── fonts/
│   ├── Inter-Bold.ttf
│   └── Inter-Regular.ttf
│
├── AVL_Visualizer.cbp
├── main.cpp
├── README.md
└── .gitignore
```

Las bibliotecas externas GLFW y Dear ImGui no se incluyen en el repositorio. Cada usuario deberá descargarlas y colocarlas en las rutas indicadas en las instrucciones de instalación.

## Descripción de los archivos

### Módulo AVL (`AVL/`)

| Archivo | Tipo | Descripción |
|---|---|---|
| `nodo.h` | Cabecera | Define la estructura `Nodo`, que representa cada elemento del árbol. Almacena la clave entera (`dato`) y los punteros a los hijos izquierdo y derecho. |
| `arbol_avl.h` | Cabecera | Declara la clase `ArbolAVL`, sus atributos y operaciones públicas: insertar, eliminar, buscar, recorrer, consultar factores de equilibrio, comprobar el balance y ejecutar el balanceo. |
| `arbol_avl.cpp` | Implementación | Implementa la lógica del árbol: inserción, eliminación, búsqueda, cálculo de altura y factor de equilibrio, recorridos, detección de desbalance, rotaciones y balanceo. |
| `listas.h` | Cabecera | Implementa la estructura de lista simplemente enlazada `Lista`, utilizada para almacenar caminos, nodos visitados y resultados de recorridos. Incluye operaciones de inserción, consulta, longitud, copia y liberación de memoria. |
| `estructuras_aux.h` | Cabecera | Define las estructuras auxiliares `ColaNodos` y `PilaNodos`, utilizadas para gestionar nodos durante los recorridos por anchura (BFS) y profundidad (DFS). |
| `resultados.h` | Cabecera | Define las estructuras `ResultadoOperacion`, `PasoRotacion` y `ResultadoBalanceo`, utilizadas para almacenar mensajes, caminos, nodos visitados y pasos de rotación. |

### Interfaz gráfica (`interfaz/`)

| Archivo | Tipo | Descripción |
|---|---|---|
| `interfaz_avl.h` | Cabecera | Declara las funciones y elementos necesarios para inicializar y ejecutar la interfaz gráfica del visualizador AVL. |
| `interfaz_avl.cpp` | Implementación | Implementa la interfaz gráfica con Dear ImGui, GLFW y OpenGL. Gestiona los controles, la representación visual del árbol, las animaciones, las notificaciones, el historial y la interacción con la clase `ArbolAVL`. |

### Punto de entrada y configuración

| Archivo | Tipo | Descripción |
|---|---|---|
| `main.cpp` | Implementación | Contiene el punto de entrada del programa (`main`), encargado de iniciar la aplicación y llamar al módulo de la interfaz gráfica. |
| `AVL_Visualizer.cbp` | Proyecto Code::Blocks | Define los objetivos Debug y Release, el estándar C++14, las rutas de inclusión, las bibliotecas y los archivos fuente que deben compilarse. |
| `fonts/Inter-Regular.ttf` | Fuente tipográfica | Variante regular de la tipografía Inter utilizada en la interfaz. |
| `fonts/Inter-Bold.ttf` | Fuente tipográfica | Variante negrita de la tipografía Inter utilizada en títulos y elementos destacados. |
| `external/README.md` | Documentación | Contiene las indicaciones sobre las dependencias externas necesarias. |
| `.gitignore` | Configuración Git | Evita subir archivos generados durante la compilación, ejecutables, objetos, bibliotecas descargadas y configuraciones locales. |


## Limitaciones del programa

El visualizador AVL establece ciertos límites para mantener una representación gráfica clara y permitir que las operaciones y animaciones se ejecuten correctamente.

| Característica | Límite establecido |
|---|---:|
| Cantidad máxima de niveles | 7 niveles |
| Cantidad máxima de nodos | 63 nodos |
| Valores repetidos | No permitidos |
| Valores de los nodos | Números enteros |
| Velocidad de animación | Ajustable mediante el deslizador de velocidad |

### Consideraciones

- **Niveles del árbol:** el programa permite establecer un máximo de 7 niveles. Esta restricción busca evitar que los nodos se superpongan y que la representación del árbol pierda claridad.

- **Cantidad de nodos:** se establece un máximo de 63 nodos para mantener una distribución visual adecuada y facilitar la observación de las operaciones.

- **Valores repetidos:** no se permite insertar claves duplicadas, ya que cada nodo del árbol debe contener un valor único.

- **Balanceo automático:** el árbol mantiene las propiedades de un árbol AVL mediante las operaciones de balanceo correspondientes.

- **Visualización:** los límites establecidos buscan conservar la legibilidad de los nodos, las conexiones, los factores de equilibrio y las animaciones.

**Nota:** estos límites son restricciones de visualización y funcionamiento establecidas por el proyecto, no límites matemáticos de los árboles AVL.

### Comportamiento de las operaciones

- **Inserción:** no permite insertar claves repetidas ni crear nodos fuera del máximo de niveles configurado.
- **Eliminación:** permite seleccionar el sucesor (menor de los mayores) o el predecesor (mayor de los menores) cuando el nodo tiene dos hijos.
- **Balanceo:** permite ejecutar las rotaciones necesarias para recuperar las propiedades de balance AVL y visualizar los pasos correspondientes.
- **Búsqueda:** permite realizar búsquedas por profundidad (DFS) y anchura (BFS).
- **Recorridos:** permite visualizar los recorridos preorden, inorden y posorden.
- **Visualización:** la legibilidad del árbol puede disminuir cuando se utilizan muchos niveles o ventanas de dimensiones reducidas.
- **Recursos:** la cantidad práctica de elementos depende de la memoria disponible y de los recursos del equipo.

## Requisitos del sistema

Para ejecutar y compilar el proyecto se necesita:

- Sistema operativo Windows de 64 bits.
- Code::Blocks.
- GNU GCC / MinGW-w64 de 64 bits.
- Estándar de compilación C++14.
- GLFW 3.5.1 para MinGW-w64 de 64 bits.
- Dear ImGui compatible con la API utilizada por el proyecto.
- OpenGL, mediante las bibliotecas del sistema de Windows.

**Importante:** el compilador y las bibliotecas deben tener arquitecturas compatibles. No se debe utilizar una biblioteca GLFW compilada para Visual C++ (`.lib`) con MinGW. El proyecto utiliza la biblioteca estática `libglfw3.a`.

## Instalación de las bibliotecas externas

Las bibliotecas externas no están incluidas en este repositorio para mantener el proyecto ligero y evitar subir archivos de terceros.

Antes de compilar el programa, cada usuario deberá descargar las bibliotecas necesarias y colocarlas en las ubicaciones indicadas a continuación.

### 1. Descargar el proyecto

Puedes obtener el proyecto de dos maneras:

**Opción 1: Clonar el repositorio**

```bash
git clone https://github.com/odachavez/Proyecto2P.git
```

**Opción 2: Descargar como ZIP**

1. Ingresa al repositorio en GitHub.
2. Haz clic en el botón **Code**.
3. Selecciona **Download ZIP**.
4. Extrae el contenido en una ubicación de tu computadora.

### 2. Descargar e instalar GLFW

GLFW es la biblioteca encargada de gestionar las ventanas, entradas del usuario y el contexto gráfico.

1. Ingresa a la página oficial: https://www.glfw.org/download.html
2. Descarga la distribución precompilada para Windows de 64 bits compatible con MinGW-w64.
3. Extrae el archivo descargado.
4. Entra a a carpeta con el nombre `glfw-3.5.1.bin.WIN64/`.
5. Copia las carpetas `include/` y `lib-mingw-w64/` dentro de `external/glfw/`.

La estructura debe quedar de la siguiente manera:

```text
external/
└── glfw/
    ├── include/
    │   └── GLFW/
    │       ├── glfw3.h
    │       └── glfw3native.h
    │
    └── lib-mingw-w64/
        └── libglfw3.a
```

**Importante:** verifica que la biblioteca corresponda a la arquitectura de 64 bits y sea compatible con el compilador MinGW utilizado en Code::Blocks.

### 3. Descargar e instalar Dear ImGui

Dear ImGui es la biblioteca utilizada para implementar la interfaz gráfica del programa.

1. Ingresa al repositorio oficial: https://github.com/ocornut/imgui
2. Descarga el código fuente de una versión compatible con el proyecto.
3. Extrae los archivos dentro de `external/imgui/`.
4. Comprueba que estén presentes los archivos principales y la carpeta `backends/`.

La estructura mínima necesaria es:

```text
external/
└── imgui/
    ├── imgui.cpp
    ├── imgui.h
    ├── imgui_draw.cpp
    ├── imgui_tables.cpp
    ├── imgui_widgets.cpp
    ├── imconfig.h
    ├── imgui_internal.h
    ├── imstb_rectpack.h
    ├── imstb_textedit.h
    ├── imstb_truetype.h
    │
    └── backends/
        ├── imgui_impl_glfw.cpp
        ├── imgui_impl_glfw.h
        ├── imgui_impl_opengl3.cpp
        ├── imgui_impl_opengl3.h
        └── imgui_impl_opengl3_loader.h
```

**Importante:** todos los archivos deben pertenecer a la misma versión de Dear ImGui. No mezcles archivos de diferentes versiones.

El proyecto ya tiene registrados los archivos `.cpp` necesarios en Code::Blocks, por lo que no será necesario agregarlos manualmente si respetas la estructura indicada.

### 4. Verificar la estructura del proyecto

Antes de continuar, comprueba que las bibliotecas estén ubicadas correctamente.

La estructura general debe ser similar a esta:

```text
Proyecto2P/
│
├── AVL/
├── interfaz/
├── external/
│   ├── glfw/
│   │   ├── include/
│   │   └── lib-mingw-w64/
│   │
│   └── imgui/
│       ├── backends/
│       └── archivos de ImGui
│
├── fonts/
├── obj/
├── bin/
│
├── main.cpp
└── AVL_Visualizer.cbp
```

Las carpetas `obj/` y `bin/` pueden generarse automáticamente al compilar el proyecto, por lo que no es necesario descargarlas como bibliotecas externas.

## Configuración y compilación en Code::Blocks

Una vez instaladas las bibliotecas, sigue estos pasos para abrir, verificar y compilar el proyecto.

### 1. Abrir el proyecto

1. Ejecuta Code::Blocks.
2. Selecciona **File > Open**.
3. Busca la carpeta del proyecto.
4. Abre el archivo `AVL_Visualizer.cbp`.

Se recomienda abrir el archivo `.cbp` en lugar de crear un proyecto nuevo, ya que este contiene la configuración de compilación y los archivos fuente registrados.

### 2. Verificar el compilador

Ingresa a:

**Settings > Compiler > Toolchain executables**

Comprueba que Code::Blocks esté utilizando una instalación de MinGW-w64 de 64 bits.

Verifica que las herramientas correspondan a la misma instalación:

- `gcc.exe`
- `g++.exe`
- `mingw32-make.exe`
- `gdb.exe`

### 3. Verificar las rutas de inclusión

Ingresa a:

**Project > Build options > Search directories > Compiler**

Comprueba que estén registradas las siguientes rutas relativas:

```text
external/imgui
external/imgui/backends
external/glfw/include
AVL
interfaz
```

Estas rutas permiten que el compilador encuentre los encabezados necesarios para construir el programa.

### 4. Verificar las rutas del enlazador

Ingresa a:

**Project > Build options > Search directories > Linker**

Debe estar registrada la siguiente ruta:

```text
external/glfw/lib-mingw-w64
```

Esta carpeta contiene la biblioteca compilada de GLFW que necesita el enlazador.

### 5. Verificar las bibliotecas del enlazador

Ingresa a:

**Project > Build options > Linker settings**

Comprueba que estén agregadas las siguientes bibliotecas:

```text
glfw3
opengl32
gdi32
user32
imm32
```

El archivo `libglfw3.a` debe encontrarse en la ruta configurada en el paso anterior.

**Importante:** no agregues nuevamente la biblioteca GLFW si ya está registrada en la configuración del proyecto. Evita también duplicar rutas o utilizar rutas absolutas pertenecientes a otra computadora.

### 6. Compilar y ejecutar el programa

Una vez verificadas las configuraciones:

1. Selecciona el objetivo de compilación **Debug** o **Release**.
2. Ingresa a **Build > Clean** para limpiar archivos de compilaciones anteriores.
3. Selecciona **Build > Build** o presiona `F9`.
4. Espera a que finalice la compilación.
5. Si no aparecen errores, ejecuta el programa.

**Importante:** ejecuta el programa desde la carpeta raíz `Proyecto2P`, para que pueda localizar correctamente los archivos de tipografía almacenados en `fonts/`.

## Solución de problemas frecuentes

| Problema o mensaje | Posible solución |
|---|---|
| `GLFW/glfw3.h: No such file or directory` | Verifica la ubicación de `external/glfw/include` y las rutas de inclusión. |
| `cannot find -lglfw3` | Comprueba que exista `libglfw3.a` y que la ruta del enlazador sea correcta. |
| `file format not recognized` | Verifica que GLFW sea compatible con MinGW-w64 y su arquitectura. |
| `undefined reference` a funciones de GLFW | Comprueba que GLFW esté correctamente enlazada y que las bibliotecas estén en el orden adecuado. |
| `imgui.h: No such file or directory` | Verifica la ubicación de Dear ImGui y las rutas de inclusión. |
| Errores relacionados con funciones de ImGui | Comprueba que todos los archivos pertenezcan a una misma versión y que sus archivos `.cpp` estén registrados en el proyecto. |
| No se muestran las tipografías | Comprueba que los archivos `.ttf` estén dentro de `fonts/` y ejecuta el programa desde la carpeta raíz. |
| El proyecto no encuentra archivos fuente | Comprueba que los archivos estén registrados en el `.cbp` y que sus rutas sean relativas y correctas. |

Si después de realizar estas comprobaciones el proyecto sigue sin compilar, verifica los mensajes de error generados por Code::Blocks para identificar qué dependencia o configuración está fallando.

## Tecnologías utilizadas

- C++14
- Dear ImGui
- GLFW 3.5.1
- OpenGL
- Code::Blocks
- GNU GCC / MinGW-w64

---

