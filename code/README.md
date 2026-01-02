# Documentación

## Multiplicación de matrices
### Programa principal
El programa principal `matrix_multiplication.cpp` permite reconocer todos los tipos de archivos generados por script `matrix_generator.py`, calculando el tiempo de ejecución de cada algoritmo (Naive y Strassen). 
Este programa logra guardar los resultados de la matris en un archivo correspondiente, junto con su tiempo de ejecicion en otro archivo de la carpeta `measurements`.
### Scripts
La carpeta `Scripts` guarda el script para crear los archivos que se utilizarán para probar los algoritmos, además junto a ese script está el script para graficar los resultados en la carpeta `plots`, este recorre todos los archivos de `measurements` que fueron generados y los agrupa por tamaño, dimensión y tipo de matriz, recolecta los 3 casos (a,b,c) y hace un promedio entre ellos y los termina gráficando.

## Ordenamiento de arreglo unidimensional
### Programa principal
El programa principal `sorting.cpp` implementa varios algoritmos de ordenamiento, incluyendo **InsertionSort**, **MergeSort**, **PandaSort**, **QuickSort** y **Sort**. El objetivo del programa es ordenar arreglos unidimensionales de números enteros (de 1 y 7 dígitos). Cada algoritmo es probado bajo diferentes configuraciones de datos, como arreglos ascendentes, descendentes y aleatorios. El tiempo de ejecución de cada algoritmo es calculado y registrado para su comparación.

### Scripts
La carpeta `scripts` guarda el script para crear los archivos que se utilizarán para probar los algoritmos, además junto a ese script está el script para graficar los resultados en la carpeta `plots`, este recorre todos los archivos de `measurements` que fueron generados y los agrupa por tamaño, tipo de algoritmo, recolecta los 3 casos (a,b,c) y compara el rendimiento de los diferentes algoritmos.

## Uso del Makefile
Todo lo anterior se puede ejecutar haciendo `make run` o `make all` por consola estando en el path de la carpeta `sorting` o `matrix_multiplication`, ademas existe el comando `make clean` que limpia las carpetas y `make clear` que ademas limpia la terminal.

