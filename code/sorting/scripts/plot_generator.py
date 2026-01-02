import os
import matplotlib.pyplot as plt
import re
from collections import defaultdict

# Configuración
input_dir = "../data/measurements/"
output_dir = "../data/plots/"
os.makedirs(output_dir, exist_ok=True)

# Parámetros conocidos
N = [10**1, 10**3, 10**4, 10**5]
T = ["ascendente", "descendente", "aleatorio"]
D = ["D1", "D7"]
M = ["a", "b", "c"]
algoritmos = ["InsertionSort", "MergeSort", "PandaSort", "QuickSort", "Sort"]

# Diccionario para almacenar datos agrupados
datos = defaultdict(lambda: defaultdict(list))  # {(t, d, alg): {n: [tiempos]}}

# Regex para extraer metadata
patron = re.compile(r"(\d+)_(ascendente|descendente|aleatorio)_(D\d)_([abc])\.txt")

# Leer archivos y organizar datos
for archivo in os.listdir(input_dir):
    match = patron.match(archivo)
    if match:
        n, t, d, m = match.groups()
        ruta = os.path.join(input_dir, archivo)

        with open(ruta, "r") as f:
            lineas = f.readlines()
            tiempos = {}
            for linea in lineas:
                for alg in algoritmos:
                    if alg in linea:
                        tiempo = float(linea.strip().split(":")[1].strip().replace("[s]", ""))
                        tiempos[alg] = tiempo
            for alg, tiempo in tiempos.items():
                datos[(t, d, alg)][int(n)].append(tiempo)

# Promediar y graficar
for t in T:
    for d in D:
        plt.figure()
        for alg in algoritmos:
            x = []
            y = []
            for n in sorted(N):
                tiempos = datos[(t, d, alg)].get(n, [])
                if tiempos:
                    x.append(n)
                    y.append(sum(tiempos) / len(tiempos))
            if x and y:
                plt.plot(x, y, marker='o', label=alg)

        plt.title(f"Orden: {t}, Dimensión: {d}")
        plt.xlabel("Tamaño del arreglo")
        plt.ylabel("Tiempo promedio (s)")
        plt.legend()
        plt.grid(True)
        plt.xscale("log")
        plt.tight_layout()
        nombre_plot = f"{t}_{d}.png".replace(" ", "_")
        plt.savefig(os.path.join(output_dir, nombre_plot))
        plt.close()

print("Gráficos generados en:", output_dir)
