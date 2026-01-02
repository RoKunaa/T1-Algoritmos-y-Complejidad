#include<iostream>
#include<vector>

// Implementación basada principalmente en "Algorithms Illuminate, Part 1, Tim Roughgarden.", adaptado utilizando IA (chatgpt)
// Ademas de ser adaptado utilizando IA (ChatGPT y DeepSeek)
std::vector<std::vector<int>> sumar(const std::vector<std::vector<int>> &A, const std::vector<std::vector<int>> &B) {
    int n = A.size();
    std::vector<std::vector<int>> C(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

std::vector<std::vector<int>> restar(const std::vector<std::vector<int>> &A, const std::vector<std::vector<int>> &B) {
    int n = A.size();
    std::vector<std::vector<int>> C(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

std::vector<std::vector<int>> strassen(const std::vector<std::vector<int>> &A, const std::vector<std::vector<int>> &B) {
    int n = A.size(); std::vector<std::vector<int>> C(n, std::vector<int>(n, 0));
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int newSize = n/2;
    std::vector<std::vector<int>> A11(newSize, std::vector<int>(newSize)), A12(newSize, std::vector<int>(newSize)), A21(newSize, std::vector<int>(newSize)), A22(newSize, std::vector<int>(newSize)),
           B11(newSize, std::vector<int>(newSize)), B12(newSize, std::vector<int>(newSize)), B21(newSize, std::vector<int>(newSize)), B22(newSize, std::vector<int>(newSize));

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];
            A22[i][j] = A[i + newSize][j + newSize];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];
            B22[i][j] = B[i + newSize][j + newSize];
        }
    }

    std::vector<std::vector<int>> M1 = strassen(sumar(A11, A22), sumar(B11, B22));
    std::vector<std::vector<int>> M2 = strassen(sumar(A21, A22), B11);
    std::vector<std::vector<int>> M3 = strassen(A11, restar(B12, B22));
    std::vector<std::vector<int>> M4 = strassen(A22, restar(B21, B11));
    std::vector<std::vector<int>> M5 = strassen(sumar(A11, A12), B22);
    std::vector<std::vector<int>> M6 = strassen(restar(A21, A11), sumar(B11, B12));
    std::vector<std::vector<int>> M7 = strassen(restar(A12, A22), sumar(B21, B22));

    std::vector<std::vector<int>> C11 = sumar(restar(sumar(M1, M4), M5), M7);
    std::vector<std::vector<int>> C12 = sumar(M3, M5);
    std::vector<std::vector<int>> C21 = sumar(M2, M4);
    std::vector<std::vector<int>> C22 = sumar(restar(sumar(M1, M3), M2), M6);

    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            C[i][j] = C11[i][j];
            C[i][j + newSize] = C12[i][j];
            C[i + newSize][j] = C21[i][j];
            C[i + newSize][j + newSize] = C22[i][j];
        }
    }

    return C;
}