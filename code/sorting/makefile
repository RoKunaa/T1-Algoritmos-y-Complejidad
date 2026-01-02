# Rutas
Python_generator = scripts/array_generator.py
Plot_generator = scripts/plot_generator.py
CPP = sorting.cpp algorithms/insertionsort.cpp algorithms/mergesort.cpp algorithms/pandasort.cpp algorithms/quicksort.cpp algorithms/sort.cpp
Name = sorting

INPUT_DIR = data/array_input
OUTPUT_DIR = data/array_output
MEASUREMENTS_DIR = data/measurements
PLOTS_DIR = data/plots

all: run
data: $(Python_generator)
	@echo "Ejecutando generacion de Casos de prueba..."
	cd scripts && python3 array_generator.py
	@echo "Terminado ✅\n"

plot: $(Plot_generator)
	@echo "Generando gráficos..."
	cd scripts && python3 plot_generator.py
	@echo "Terminado ✅\n"

ejecutar:
	@echo "Compilado..."
	g++ -std=c++17 -O2 -o $(Name) $(CPP) && ./$(Name)

run: data ejecutar plot
clean:
	@rm -rf $(INPUT_DIR)/* $(OUTPUT_DIR)/* $(MEASUREMENTS_DIR)/* $(PLOTS_DIR)/* $(Name)
clear: clean
	clear
reset: clear run