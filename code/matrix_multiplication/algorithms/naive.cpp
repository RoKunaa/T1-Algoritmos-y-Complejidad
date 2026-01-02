#include <iostream>
#include <vector>
// Implementación basada principalmente en el siguiente foro 'https://www.geeksforgeeks.org/dsa/strassens-matrix-multiplication/'
std::vector <std::vector<int>> naive(std::vector<std::vector<int>> &A, std::vector<std::vector<int>> &B) {
    int n = A.size(), m = A[0].size(), q = B[0].size();        
    std::vector<std::vector<int>> C(n, std::vector<int>(q));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < m; k++) 
                C[i][j] += A[i][k] * B[k][j];
        }
    }
    return C;
}