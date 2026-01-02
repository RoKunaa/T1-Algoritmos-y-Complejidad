#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <regex>
#include <map>
#include <dirent.h>
// --- Headers ---
#include "algorithms/naive.h" 
#include "algorithms/strassen.h"

// Función para leer una matriz desde un archivo de texto
std::vector<std::vector<int>> readMatrixFromFile(const std::string &filepath) {
    std::vector<std::vector<int>> matrix;
    std::ifstream file(filepath); // Abrir el archivo
    if (!file.is_open()){
        std::cerr << "Error al abrir: " << filepath << std::endl;
        return matrix; // Si no se puede abrir el archivo, retornar una matriz vacía
    }
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line); 
        std::vector<int> row;
        int val;
        while (iss >> val) row.push_back(val); // Leer los valores de la línea y agregarlos a la fila
        matrix.push_back(row); // Añadir la fila a la matriz
    }
    file.close();
    return matrix;
}

// Función para listar los archivos en un directorio dado
std::vector<std::string> listFilesDirectory(const std::string &dirpath) {
    std::vector<std::string> files;
    DIR* dir;
    struct dirent* entry;
    if ((dir = opendir(dirpath.c_str())) != nullptr) {
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_REG) files.push_back(entry->d_name);
        }
        closedir(dir);
    } 
    else std::cerr << "Error al abrir el directorio: " << dirpath << std::endl;
    return files;
}

// Función para guardar la matriz resultante en un archivo
void saveResultValue(const std::vector<std::vector<int>> &matrix, const std::string &filepath) {
    std::ofstream out(filepath); // Abrir el archivo
    if (!out.is_open()) {
        std::cerr << "Error al crear archivo: " << filepath << std::endl;
        return;
    }    
    if (!matrix.empty() && !matrix[0].empty()) {
        for (const auto &row : matrix) {
            for (size_t j = 0; j < row.size(); ++j) {
                out << row[j];
                if (j + 1 < row.size()) out << " ";
            }
            out << std::endl; // Nueva línea al final de cada fila
        }
    }
    else out << "Resultado: (matriz vacía)";
    out.close(); // Cerrar el archivo
}

// Función principal
int main() {
    const std::string inputdir = "data/matrix_input/"; // Entrada de matrices
    const std::string outputdir = "data/measurements/"; // Tiempos de ejecución
    const std::string resultdir = "data/matrix_output/"; // Resultados de la multiplicación

    // Listar los archivos de entrada
    std::vector<std::string> inputFiles = listFilesDirectory(inputdir);
    if (inputFiles.empty()) { // Si no se encontraron archivos
        std::cerr << "No hay archivos en: " << inputdir << std::endl;
        return 1;
    }

    // Agrupar los archivos en pares (_1.txt y _2.txt)
    std::map<std::string, std::pair<std::string, std::string>> matrixPairs;
    std::regex filePattern(R"((\d+)_([a-z]+)_(D\d+)_(\w)_([12])\.txt)"); // Expresión regular para identificar los archivos
    std::smatch match;

    // Agrupar archivos según la expresión regular
    for (const auto& filename : inputFiles) {
        if (std::regex_match(filename, match, filePattern)) {
            std::string baseName = match[1].str() + "_" + match[2].str() + "_" + match[3].str() + "_" + match[4].str();
            int matrixNumber = std::stoi(match[5]);
            if (matrixNumber == 1) matrixPairs[baseName].first = filename; // Guardar archivo _1.txt
            else if (matrixNumber == 2) matrixPairs[baseName].second = filename; // Guardar archivo _2.txt
        }
    }

    std::cout << "Resultados de tiempos de multiplicación (en segundos):\n";
    for (const auto& [baseName, files] : matrixPairs) {
        if (files.first.empty() || files.second.empty()) continue; // Si faltan archivos, saltar al siguiente par

        std::string file1 = inputdir + files.first;
        std::string file2 = inputdir + files.second;

        // Leer las matrices A y B
        std::vector<std::vector<int>> A = readMatrixFromFile(file1);
        std::vector<std::vector<int>> B = readMatrixFromFile(file2);
        if (A.empty() || B.empty() || A.size() != B.size()) continue; // Si las matrices están vacías o no tienen el mismo tamaño, saltar al siguiente par

        // Naive
        clock_t startNaive = clock();
        auto resultNaive = naive(A, B);
        clock_t endNaive = clock();
        double timeNaive = double(endNaive - startNaive) / CLOCKS_PER_SEC;

        // Strassen
        clock_t startStrassen = clock();
        auto resultStrassen = strassen(A, B);
        clock_t endStrassen = clock();
        double timeStrassen = double(endStrassen - startStrassen) / CLOCKS_PER_SEC;

        // Mostrar los resultados de los tiempos
        std::cout << "Archivo base: " << baseName << std::endl;
        std::cout << "\tTamaño: " << A.size() << "x" << A.size() << std::endl;
        std::cout << "\tTiempo Naive: " << timeNaive << "[s]" << std::endl;
        std::cout << "\tTiempo Strassen: " << timeStrassen << "[s]" << std::endl << std::endl;

        // Guardar los tiempos de ejecución en un archivo
        std::ofstream timeFile(outputdir + baseName + "_times.txt");
        if (timeFile.is_open()) {
            timeFile << "Tamaño: " << A.size() << "x" << A.size() << std::endl;
            timeFile << "Naive: " << timeNaive << " [s]" << std::endl;
            timeFile << "Strassen: " << timeStrassen << " [s]" << std::endl;
            timeFile.close();
        }

        // Guardar los resultados de la multiplicación (solo el valor de la esquina superior izquierda)
        saveResultValue(resultNaive, resultdir + baseName + "_naive_result.txt");
        saveResultValue(resultStrassen, resultdir + baseName + "_strassen_result.txt");
    }

    return 0;
}