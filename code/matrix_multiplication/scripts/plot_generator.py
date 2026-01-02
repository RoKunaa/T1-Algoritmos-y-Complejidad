import os
import matplotlib.pyplot as plt
import re
from collections import defaultdict
import numpy as np

# Configuración
input_dir = "../data/measurements/"
output_dir = "../data/plots/"
os.makedirs(output_dir, exist_ok=True)

# Parámetros conocidos
N = [2**4, 2**6, 2**8, 2**10]  # 16, 64, 256, 1024
T = ["dispersa", "diagonal", "densa"]
D = ["D0", "D10"]
algoritmos = ["Naive", "Strassen"]

# Estructura de datos corregida - usando listas para almacenar tiempos
datos = defaultdict(lambda: defaultdict(lambda: defaultdict(lambda: defaultdict(list))))

# Regex para extraer metadata
patron = re.compile(r"(\d+)_([a-zA-Z]+)_(D\d+)_([a-zA-Z])_times\.txt")

# Leer archivos y organizar datos
print("Procesando archivos...")
archivos_procesados = 0

for archivo in os.listdir(input_dir):
    match = patron.match(archivo)
    if match:
        n, t, d, m = match.groups()
        n = int(n)
        ruta = os.path.join(input_dir, archivo)
        try:
            with open(ruta, "r") as f:
                contenido = f.read()
                tiempos = {}
                # Extraer tiempos para Naive
                match_naive = re.search(r"Naive: ([\d.e+-]+) \[s\]", contenido)
                if match_naive:
                    tiempos["Naive"] = float(match_naive.group(1))
                    print(f"   Naive: {tiempos['Naive']} s")
                else:
                    print("   No se encontró tiempo para Naive")
                # Extraer tiempos para Strassen
                match_strassen = re.search(r"Strassen: ([\d.e+-]+) \[s\]", contenido)
                if match_strassen:
                    tiempos["Strassen"] = float(match_strassen.group(1))
                    print(f"   Strassen: {tiempos['Strassen']} s")
                else:
                    print("   No se encontró tiempo para Strassen")

                # Almacenar tiempos
                for alg, tiempo in tiempos.items():
                    datos[t][d][alg][n].append(tiempo)
                
                archivos_procesados += 1
        except Exception as e:
            print(f"Error procesando {archivo}: {str(e)}")
    else:
        print(f"Archivo ignorado (no coincide con el patrón): {archivo}")

# Función para generar gráficos mejorada
def generar_grafico(tipo, dominio, datos):
    plt.figure(figsize=(10, 6))

    # Preparar datos para Naive y Strassen
    x_naive = sorted(datos["Naive"].keys())
    y_naive = [np.mean(datos["Naive"][n]) for n in x_naive]
    x_strassen = sorted(datos["Strassen"].keys())
    y_strassen = [np.mean(datos["Strassen"][n]) for n in x_strassen]
    
    # Graficar Naive y Strassen
    if x_naive and y_naive:
        plt.plot(x_naive, y_naive, 'b-o', label='Naive', linewidth=2, markersize=8)
    if x_strassen and y_strassen:
        plt.plot(x_strassen, y_strassen, 'r-s', label='Strassen', linewidth=2, markersize=8)
    
    # Configurar gráfico
    plt.title(f"Multiplicación de Matrices\nTipo: {tipo}, Dominio: {dominio}", pad=20)
    plt.xlabel("Tamaño de la matriz (nxn)", labelpad=10)
    plt.ylabel("Tiempo promedio (s)", labelpad=10)
    plt.legend()
    plt.xscale("log")
    plt.yscale("log")
    plt.grid(True, which="both", linestyle='--', alpha=0.7)
    plt.xticks(N, labels=[str(n) for n in N])
    plt.tight_layout()
    
    # Guardar gráfico
    nombre_plot = f"matrices_{tipo}_{dominio}.png".replace(" ", "_")
    plt.savefig(os.path.join(output_dir, nombre_plot), dpi=300, bbox_inches='tight')
    plt.close()
    print(f"-> Gráfico generado: {nombre_plot}")

# Generar gráficos
print("\nGenerando gráficos...")
for tipo in T:
    for dominio in D:
        # Verificar si hay datos para este tipo y dominio
        if tipo in datos and dominio in datos[tipo]:
            generar_grafico(tipo, dominio, datos[tipo][dominio])
        else:
            print(f"Advertencia: No hay datos suficientes para {tipo} {dominio}")
print("\nProceso completado. Gráficos guardados en:", output_dir)