# Visualizador de vóxeles de fémur

Visualizador volumétrico interactivo en C++ / OpenGL que reconstruye un fémur
a partir de una serie de cortes tomográficos (imágenes PNG en escala de
grises) y renderiza su superficie con suavizado laplaciano.

Proyecto de la asignatura de Computación Gráfica.

## Cómo funciona

1. **Carga del volumen** (`VoxelVolume`): lee todos los `.png` de una carpeta
   (ordenados por nombre), cada imagen es una capa en el eje Z. Un píxel
   distinto de cero se considera hueso. La rejilla se guarda como 1 bit por
   vóxel para ahorrar memoria (~24 MB en vez de ~190 MB para 400×512×964).
2. **Extracción de superficie**: solo se conservan los vóxeles activos con al
   menos una cara expuesta al aire o al borde del volumen; los vóxeles
   internos no aportan geometría visible y se descartan.
3. **Suavizado** (`SmoothMeshGenerator`): se aplica suavizado laplaciano sobre
   los vértices de la malla de superficie para eliminar el aspecto de
   "cubos" propio de los datos voxelizados.
4. **Render** (`VoxelRenderer` + `Shader`): la malla suavizada se sube a un
   VAO/VBO/EBO y se dibuja con iluminación (`Lighting.h`) y transparencia
   opcional.
5. **Interacción** (`Application` + `OrbitCamera`): ventana GLFW con cámara
   orbital, planos de corte por eje y controles de luz/transparencia.

## Requisitos

- macOS
- `clang++` con soporte C++17
- [GLFW](https://www.glfw.org/) y [GLM](https://github.com/g-truc/glm)
  instalados vía Homebrew (`brew install glfw glm`) y disponibles por
  `pkg-config`
- Frameworks del sistema: OpenGL, Cocoa, IOKit, CoreVideo (ya presentes en
  macOS)

## Compilar y ejecutar

```sh
make          # compila en build/ y genera bin/bone_visualizer
make run      # compila (si hace falta) y ejecuta con "serie 2" por defecto
make clean    # borra build/ y bin/
```

También se puede indicar otra carpeta de imágenes como argumento:

```sh
./bin/bone_visualizer "ruta/a/otra/serie"
```

## Controles

| Control                  | Acción                                              |
|---------------------------|------------------------------------------------------|
| Arrastrar mouse            | Orbitar cámara                                        |
| Rueda del mouse            | Acercar / alejar                                      |
| `R`                        | Reiniciar cámara                                      |
| `1` / `2` / `3`            | Activar/desactivar corte en eje X / Y / Z             |
| `Tab`                      | Seleccionar eje activo para ajustar el corte           |
| Flecha Arriba / Abajo      | Mover el plano de corte del eje seleccionado          |
| `L`                        | Activar/desactivar luz secundaria                      |
| `T`                        | Alternar transparencia                                 |
| `P`                        | Guardar captura de pantalla en `screenshots/`          |
| `ESC`                      | Salir                                                  |

## Estructura del proyecto

```
include/            Headers (Application, VoxelVolume, VoxelRenderer, ...)
src/                 Implementación (.cpp)
shaders/             Shaders GLSL usados por el pipeline de render
serie 2/             Serie de imágenes PNG de entrada (cortes tomográficos)
Makefile             Build sin CMake (make / make run / make clean)
```
