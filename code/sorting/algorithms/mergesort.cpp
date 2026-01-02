#include <iostream>
#include <vector>
// Implementación basada principalmente en el repositorio de GitHub 'https://github.com/Dev-XYS/Algorithms/blob/master/Merge-Sort.cpp'
// Además modificada con IA (ChatGPT, DeepSeek)
void merge(std::vector<int> &array, int left, int midle, int right) {
    int n1 = midle - left + 1;
    int n2 = right - midle;
    std::vector<int> L(n1), R(n2);

    for(int i=0; i< n1 ;i++) L[i] = array[left + i];
    for(int j=0; j< n2 ;j++) R[j] = array[midle + 1 + j];

    int k=left, i=0, j=0;
    while (i < n1 && j<n2 ) {
        if (L[i] <= R[j]) array[k++] = L[i++];
        else array[k++] = R[j++];
    }
    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];
}

// Implementación basada en slides de clases
void mergeSort(std::vector<int> &vector, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(vector, left, mid);
        mergeSort(vector, mid + 1, right);
        merge(vector, left, mid, right);
    }
}