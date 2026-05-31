# Segmentación de Otsu en C++ con OpenCV

Este proyecto implementa el método de segmentación de umbralización de Otsu utilizando C++ y la biblioteca OpenCV. Se incluyen las dos formulaciones matemáticas más comunes para calcular el umbral óptimo, ambas basadas en la varianza:

1. Minimización de la Varianza Intra-clase (Within-Class Variance).
2. Maximización de la Varianza Entre-clases (Between-Class Variance).

Ambas fórmulas conducen teóricamente al mismo umbral óptimo, ya que la varianza total de la imagen se mantiene constante.

## Estructura del Proyecto

* CMakeLists.txt: Archivo de configuración para construir el proyecto con CMake.
* include/otsu.hpp: Declaración de la clase OtsuThresholding con los métodos de cálculo de umbrales.
* src/otsu.cpp: Implementación algorítmica y detallada de ambos métodos matemáticos para Otsu.
* src/main.cpp: Código principal de demostración que lee una imagen y procesa los resultados, comparándolos con el método interno que provee OpenCV.

## Requisitos

* Compilador de C++ (soporte para C++17 o superior).
* CMake (versión 3.10 o superior).
* Biblioteca OpenCV instalada correctamente en el sistema.

## Instrucciones de Compilación

Para construir el proyecto, ejecuta los siguientes comandos desde la carpeta principal del proyecto:

mkdir build
cd build
cmake ..
make

## Uso del programa

Una vez generado el ejecutable, puedes usar el programa indicando la ruta de la imagen que deseas procesar:

./otsu_demo /ruta/a/tu/imagen.jpg

El programa realizará lo siguiente:
- Leerá la imagen especificada en escala de grises.
- Calculará e imprimirá el umbral óptimo minimizando la varianza intra-clase.
- Calculará e imprimirá el umbral óptimo maximizando la varianza entre-clases.
- Imprimirá el umbral que calcula OpenCV nativamente para la misma imagen.
- Guardará los resultados binarios como imágenes separadas en el directorio de ejecución.
