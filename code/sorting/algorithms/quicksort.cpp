#include <iostream>
#include <algorithm>
#include <vector>

// Implementación basada principalmente en el siguiente foro 'https://www.geeksforgeeks.org/dsa/quick-sort-algorithm/'
// Ademas de ser adaptado utilizando IA (ChatGPT)
int partition(std::vector<int> &arr, int low, int high) {
    // Escoger el pivote como el elemento del medio
    int mid = low + (high - low) / 2;
    std::swap(arr[mid], arr[high]);
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) std::swap(arr[++i], arr[j]);
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(std::vector<int>& arr, int low, int high) {  
    if (low < high) {
        int pi = partition(arr, low, high); // indice del pivote
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}