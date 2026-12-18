# AVL Visualizer (Visualizador Árboles AVL)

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
AVL_Visualizer/
│
├── AVL/
│   ├── arbol_avl.cpp
│   ├── arbol_avl.h
│   ├── estructuras_aux.h
│   ├── listas.h
│   ├── nodo.h
│   └── resultados.h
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

