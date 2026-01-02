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
#include "algorithms/insertionsort.h"  
#include "algorithms/mergesort.h"    
#include "algorithms/pandasort.h"      
#include "algorithms/quicksort.h"      
#include "algorithms/sort.h"  

// Funcion para leer un arreglo en un archivo devolviendolo como vector
std::vector<int> readArrayFile(const std::string &arch) {
    std::vector<int> vector;
    std::ifstream file(arch);
    if (!file.is_open()) {
        std::cerr << "Error al abrir: " << arch << std::endl;
        return vector;
    }
    int num;
    while (file >> num) vector.push_back(num);
    file.close();
    return vector;
}

// Función para leer todos los archivos en un directorio devolviendo un vector
std::vector<std::string> listFilesInDirectory(const std::string &dirpath) {
    std::vector<std::string> vector;
    DIR *dir;
    struct dirent *entry;
    if ((dir = opendir(dirpath.c_str())) != nullptr) {
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type == DT_REG) vector.push_back(entry->d_name);
        }
        closedir(dir);  // Cerramos el directorio
    }
    else std::cerr << "Error al abrir el directorio: " << dirpath << std::endl;
    return vector;
}

// Función para guardar todos los arreglos ordenados en un archivo
void writeSortArrays(const std::string &filepath, const std::vector<int> &arrInsertion, const std::vector<int> &arrMerge, const std::vector<int> &arrPanda,
                    const std::vector<int> &arrQuick, const std::vector<int> &arrSort) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error al crear archivo: " << filepath << std::endl;
        return;
    }

    file << "InsertionSort: ";
    for (const auto& num : arrInsertion) file << num << " ";
    file << std::endl;
    file << "MergeSort: ";
    for (const auto& num : arrMerge) file << num << " ";
    file << std::endl;
    file << "PandaSort: ";
    for (const auto& num : arrPanda) file << num << " ";
    file << std::endl;
    file << "QuickSort: ";
    for (const auto& num : arrQuick) file << num << " ";
    file << std::endl;
    file << "Sort: ";
    for (const auto& num : arrSort) file << num << " ";
    file.close();  // Cerramos el archivo
}

int main (){
    const std::string inputdir = "data/array_input/";
    const std::string sortdir = "data/array_output/";
    const std::string timedir = "data/measurements/";
    
    std::vector<std::string> inputfiles = listFilesInDirectory(inputdir);
    if (inputfiles.empty()) {
        std::cerr << "No hay archivos en: " << inputdir << std::endl;
        return 0;
    }
    // Mapa para organizar los archivos por tipo de orden y digitos
    std::map<std::string, std::map<std::string, std::vector<std::string>>> archivosPorTipo;
    std::regex patron(R"((\d+)_(ascendente|descendente|aleatorio)_(D\d)_[a-z]\.txt)");  // Expresión para analizar nombres correctos
    std::smatch match;  // Coincidencia con la expresión regular

    // Clasificación de archivos según su nombre utilizando expresiones regulares
    for (const auto &filename : inputfiles) {
        if (std::regex_match(filename, match, patron)){  // Si el archivo coincide con el patrón
            std::string tam = match[1];  // Tamaño del arreglo
            std::string tipo = match[2];  // Tipo ascendente, descendente, aleatorio
            std::string digitos = match[3];  // Digitos (D1, D7)
            archivosPorTipo[tipo][digitos].push_back(filename);  // Almacenamos el archivo en el mapa
        }
    }

    std::cout << "Resultados (segundos):" << std::endl;
    // Iteramos sobre los archivos clasificados
    for (const auto& [tipo, dominios] : archivosPorTipo) {
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Tipo de orden: " << tipo << std::endl;

        for (const auto& [dominio, archivos] : dominios) {
            std::cout << "\tDominio: " << dominio << std::endl;
            std::vector<std::string> archivosOrdenados = archivos;  // Copia de la lista de archivos
            // Ordenamos los archivos por tamaño
            std::sort(archivosOrdenados.begin(), archivosOrdenados.end(), [](const std::string& a, const std::string& b) {
                int numA = std::stoi(a.substr(0, a.find('_')));  // Extraemos el tamaño del arreglo
                int numB = std::stoi(b.substr(0, b.find('_')));
                return (numA != numB) ? numA < numB : a.back() < b.back();
            });

            // Procesamos cada archivo
            for (const auto& filename : archivosOrdenados) {
                std::string filepath = inputdir + filename;
                std::vector<int> arr = readArrayFile(filepath);  // Leemos el arreglo
                if (arr.empty()) continue;  // Si no se pudo leer el arreglo

                // Creamos copias del arreglo original para cada algoritmo de ordenamiento
                std::vector<int> arrInsertion = arr, arrMerge = arr, arrPanda = arr, arrQuick = arr, arrSort = arr;
                clock_t start, end;
                double timeInsertion, timeMerge, timePanda, timeQuick, timeSort;

                // InsertionSort:
                start = clock();
                insertionSort(arrInsertion);
                end = clock();
                timeInsertion = double(end - start) / CLOCKS_PER_SEC;
                
                // MergeSort:
                start = clock();
                mergeSort(arrMerge, 0, arrMerge.size() - 1);
                end = clock();
                timeMerge = double(end - start) / CLOCKS_PER_SEC;
                
                // PandaSort:
                start = clock();
                arrPanda = pandaSort(arrPanda);
                end = clock();
                timePanda = double(end - start) / CLOCKS_PER_SEC;
                
                // QuickSort:
                start = clock();
                quickSort(arrQuick, 0 , arrQuick.size()-1);
                end = clock();
                timeQuick = double(end - start) / CLOCKS_PER_SEC;
                
                // Sort:
                start = clock();
                arrSort = sortArray(arrSort);
                end = clock();
                timeSort = double(end - start) / CLOCKS_PER_SEC;

                // Mostramos los resultados por archivo
                std::string sizeStr = filename.substr(0, filename.find('_'));
                std::cout << "\tArchivo: " << filename << std::endl;
                std::cout << "\t\tTamaño: " << sizeStr << std::endl;
                std::cout << "\t\t\tTiempo InsertionSort: " << timeInsertion << " [s]" << std::endl;
                std::cout << "\t\t\tTiempo MergeSort: " << timeMerge << " [s]" << std::endl;
                std::cout << "\t\t\tTiempo PandaSort: " << timePanda << " [s]" << std::endl;
                std::cout << "\t\t\tTiempo QuickSort: " << timeQuick << " [s]" << std::endl;
                std::cout << "\t\t\tTiempo Sort: " << timeSort << " [s]" << std::endl << std::endl;

                // Guardamos los tiempos en un archivo de salida
                std::ofstream outfile(timedir + filename);
                if (!outfile.is_open()) {
                    std::cerr << "No se pudo crear el archivo de salida: " << timedir + filename << "\n";
                    continue;
                }
                outfile << "Tamaño: " << sizeStr << std::endl;
                outfile << "InsertionSort: " << timeInsertion << " [s]" << std::endl;
                outfile << "MergeSort: " << timeMerge << " [s]" << std::endl;
                outfile << "PandaSort: " << timePanda << " [s]" << std::endl;
                outfile << "QuickSort: " << timeQuick << " [s]" << std::endl;
                outfile << "Sort: " << timeSort << " [s]" << std::endl;
                outfile.close();

                // Guardamos los arreglos ordenados en un solo archivo
                writeSortArrays(sortdir + filename, arrInsertion, arrMerge, arrPanda, arrQuick, arrSort);
            }
        }
    }
    return 0;
}