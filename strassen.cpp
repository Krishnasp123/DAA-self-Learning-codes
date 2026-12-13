// Lab 1(a): Strassen's Matrix Multiplication vs. Conventional Multiplication
// Course: Design and Analysis of Algorithms (26ECSC202)

#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
using namespace std;

using Matrix = vector<vector<int>>;

Matrix add(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Matrix sub(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

Matrix conventionalMultiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            for (int j = 0; j < n; j++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Matrix strassen(const Matrix& A, const Matrix& B) {
    int n = A.size();
    if (n == 1) {
        return {{A[0][0] * B[0][0]}};
    }
    if (n <= 32) {
        return conventionalMultiply(A, B);
    }

    int k = n / 2;
    Matrix A11(k, vector<int>(k)), A12(k, vector<int>(k)), A21(k, vector<int>(k)), A22(k, vector<int>(k));
    Matrix B11(k, vector<int>(k)), B12(k, vector<int>(k)), B21(k, vector<int>(k)), B22(k, vector<int>(k));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    Matrix M1 = strassen(add(A11, A22), add(B11, B22));
    Matrix M2 = strassen(add(A21, A22), B11);
    Matrix M3 = strassen(A11, sub(B12, B22));
    Matrix M4 = strassen(A22, sub(B21, B11));
    Matrix M5 = strassen(add(A11, A12), B22);
    Matrix M6 = strassen(sub(A21, A11), add(B11, B12));
    Matrix M7 = strassen(sub(A12, A22), add(B21, B22));

    Matrix C11 = add(sub(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(sub(add(M1, M3), M2), M6);

    Matrix C(n, vector<int>(n));
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
    return C;
}

// Pure 2x2 / recursive Strassen without threshold for exact test verification
Matrix strassenPure(const Matrix& A, const Matrix& B) {
    int n = A.size();
    if (n == 1) return {{A[0][0] * B[0][0]}};

    int k = n / 2;
    Matrix A11(k, vector<int>(k)), A12(k, vector<int>(k)), A21(k, vector<int>(k)), A22(k, vector<int>(k));
    Matrix B11(k, vector<int>(k)), B12(k, vector<int>(k)), B21(k, vector<int>(k)), B22(k, vector<int>(k));

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];         A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];     A22[i][j] = A[i + k][j + k];
            B11[i][j] = B[i][j];         B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];     B22[i][j] = B[i + k][j + k];
        }
    }

    Matrix M1 = strassenPure(add(A11, A22), add(B11, B22));
    Matrix M2 = strassenPure(add(A21, A22), B11);
    Matrix M3 = strassenPure(A11, sub(B12, B22));
    Matrix M4 = strassenPure(A22, sub(B21, B11));
    Matrix M5 = strassenPure(add(A11, A12), B22);
    Matrix M6 = strassenPure(sub(A21, A11), add(B11, B12));
    Matrix M7 = strassenPure(sub(A12, A22), add(B21, B22));

    Matrix C11 = add(sub(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(sub(add(M1, M3), M2), M6);

    Matrix C(n, vector<int>(n));
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];         C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];     C[i + k][j + k] = C22[i][j];
        }
    }
    return C;
}

void printMatrixInline(const Matrix& M) {
    cout << "[";
    for (size_t i = 0; i < M.size(); i++) {
        cout << "[";
        for (size_t j = 0; j < M[i].size(); j++) {
            cout << M[i][j] << (j + 1 < M[i].size() ? "," : "");
        }
        cout << "]" << (i + 1 < M.size() ? "," : "");
    }
    cout << "]";
}

int main() {
    cout << "=== Strassen's Matrix Multiplication Test Cases ===\n";

    // TC-01 (Normal): 2x2 matrices [[1,2],[3,4]] & [[5,6],[7,8]] -> [[19,22],[43,50]]
    Matrix A1 = {{1, 2}, {3, 4}};
    Matrix B1 = {{5, 6}, {7, 8}};
    Matrix R1 = strassenPure(A1, B1);
    cout << "TC-01 (Normal)   | 2x2 [[1,2],[3,4]] * [[5,6],[7,8]] -> ";
    printMatrixInline(R1);
    cout << "\n";

    // TC-02 (Boundary): 1x1 matrices [[7]] & [[9]] -> [[63]]
    Matrix A2 = {{7}};
    Matrix B2 = {{9}};
    Matrix R2 = strassenPure(A2, B2);
    cout << "TC-02 (Boundary) | 1x1 [[7]] * [[9]]                 -> ";
    printMatrixInline(R2);
    cout << "\n";

    // TC-03 (Special): 4x4 Identity * Random Matrix A -> Matrix A
    Matrix I4 = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };
    Matrix A3 = {
        {3, 8, 1, 4},
        {6, 2, 9, 5},
        {7, 1, 4, 2},
        {5, 3, 8, 6}
    };
    Matrix R3 = strassenPure(I4, A3);
    cout << "TC-03 (Special)  | 4x4 Identity * Matrix A           -> "
         << (R3 == A3 ? "Matches Matrix A exactly" : "Mismatch") << " ";
    printMatrixInline(R3);
    cout << "\n\n";

    // --- Performance Benchmark ---
    cout << "=== Performance Benchmark ===\n";
    srand(42);
    for (int n : {64, 128, 256, 512, 1024}) {
        Matrix A(n, vector<int>(n)), B(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
            }

        auto t1 = chrono::high_resolution_clock::now();
        Matrix C1 = strassen(A, B);
        auto t2 = chrono::high_resolution_clock::now();
        Matrix C2 = conventionalMultiply(A, B);
        auto t3 = chrono::high_resolution_clock::now();

        cout << "n=" << n
             << " | Strassen: " << chrono::duration<double, milli>(t2 - t1).count() << " ms"
             << " | Conventional: " << chrono::duration<double, milli>(t3 - t2).count() << " ms\n";
    }
    return 0;
}
