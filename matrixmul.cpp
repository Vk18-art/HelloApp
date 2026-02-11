#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

/* ---------------- Conventional Matrix Multiplication ---------------- */
vector<vector<int>> normalMultiply(const vector<vector<int>> &A,
                                   const vector<vector<int>> &B,
                                   int n)
{
    vector<vector<int>> C(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

/* ---------------- Matrix Addition ---------------- */
vector<vector<int>> add(const vector<vector<int>> &A,
                        const vector<vector<int>> &B)
{
    int n = A.size();
    vector<vector<int>> C(n, vector<int>(n));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return C;
}

/* ---------------- Matrix Subtraction ---------------- */
vector<vector<int>> sub(const vector<vector<int>> &A,
                        const vector<vector<int>> &B)
{
    int n = A.size();
    vector<vector<int>> C(n, vector<int>(n));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
    return C;
}

/* ---------------- Strassen Matrix Multiplication ---------------- */
vector<vector<int>> strassen(const vector<vector<int>> &A,
                             const vector<vector<int>> &B)
{
    int n = A.size();
    vector<vector<int>> C(n, vector<int>(n, 0));

    // Base case
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int k = n / 2;

    vector<vector<int>> A11(k, vector<int>(k));
    vector<vector<int>> A12(k, vector<int>(k));
    vector<vector<int>> A21(k, vector<int>(k));
    vector<vector<int>> A22(k, vector<int>(k));

    vector<vector<int>> B11(k, vector<int>(k));
    vector<vector<int>> B12(k, vector<int>(k));
    vector<vector<int>> B21(k, vector<int>(k));
    vector<vector<int>> B22(k, vector<int>(k));

    // Splitting matrices
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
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

    // Strassen's 7 products
    auto P1 = strassen(add(A11, A22), add(B11, B22));
    auto P2 = strassen(add(A21, A22), B11);
    auto P3 = strassen(A11, sub(B12, B22));
    auto P4 = strassen(A22, sub(B21, B11));
    auto P5 = strassen(add(A11, A12), B22);
    auto P6 = strassen(sub(A21, A11), add(B11, B12));
    auto P7 = strassen(sub(A12, A22), add(B21, B22));

    // Calculating result submatrices
    auto C11 = add(sub(add(P1, P4), P5), P7);
    auto C12 = add(P3, P5);
    auto C21 = add(P2, P4);
    auto C22 = add(sub(add(P1, P3), P2), P6);

    // Combining submatrices into result
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }

    return C;
}

/* ---------------- Main Function ---------------- */
int main()
{
    int n;
    cout << "Enter matrix size (power of 2): ";
    cin >> n;

    vector<vector<int>> A(n, vector<int>(n));
    vector<vector<int>> B(n, vector<int>(n));

    cout << "Enter Matrix A:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> A[i][j];
        }
    }

    cout << "Enter Matrix B:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> B[i][j];
        }
    }

    // Conventional multiplication timing
    auto start1 = high_resolution_clock::now();
    auto C1 = normalMultiply(A, B, n);
    auto end1 = high_resolution_clock::now();

    // Strassen multiplication timing
    auto start2 = high_resolution_clock::now();
    auto C2 = strassen(A, B);
    auto end2 = high_resolution_clock::now();

    cout << "\nResultant Matrix (Strassen):\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << C2[i][j] << " ";
        }
        cout << endl;
    }

    auto time1 = duration_cast<microseconds>(end1 - start1);
    auto time2 = duration_cast<microseconds>(end2 - start2);

    cout << "\nConventional Multiplication Time: "
         << time1.count() << " microseconds";

    cout << "\nStrassen Multiplication Time:     "
         << time2.count() << " microseconds";

    return 0;
}

