#include <iostream>
#include <vector>
// Implementación basada principalmente en el siguiente foro 'https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/'
void insertionSort(std::vector<int> &arr) {
    for (int i = 1; i < arr.size(); i++){
        int key = arr[i], j = i-1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}