# Rutas
Python_generator = scripts/matrix_generator.py
Plot_generator = scripts/plot_generator.py
CPP = matrix_multiplication.cpp algorithms/naive.cpp algorithms/strassen.cpp
Name = matrix_multiplication

INPUT_DIR = data/matrix_input
OUTPUT_DIR = data/matrix_output
MEASUREMENTS_DIR = data/measurements
PLOTS_DIR = data/plots

all: run
data: $(Python_generator)
	@echo "Ejecutando generacion de Casos de prueba..."
	cd scripts && python3 matrix_generator.py
	@echo "Terminado ✅\n"

plot: $(Plot_generator)
	@echo "Generando gráficos..."
	cd scripts && python3 plot_generator.py
	@echo "Terminado ✅\n"

ejecutar:
	@echo "Compilando..."
	g++ -std=c++17 -O2 -o $(Name) $(CPP) && ./$(Name)

run: data ejecutar plot
clean:
	@rm -rf $(INPUT_DIR)/* $(OUTPUT_DIR)/* $(MEASUREMENTS_DIR)/* $(PLOTS_DIR)/* $(Name)
clear: clean
	clear
reset: clear run