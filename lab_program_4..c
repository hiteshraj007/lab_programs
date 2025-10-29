#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ------------------ Utility Functions ------------------ //
int **allocate_matrix(int n)
{
    int **M = (int **)malloc(n * sizeof(int *));
    if (!M)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < n; i++)
    {
        M[i] = (int *)calloc(n, sizeof(int));
        if (!M[i])
        {
            perror("calloc");
            exit(EXIT_FAILURE);
        }
    }
    return M;
}

void free_matrix(int **M, int n)
{
    if (!M) return;
    for (int i = 0; i < n; i++)
        free(M[i]);
    free(M);
}

void fill_random(int **M, int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            M[i][j] = rand() % 10;
}

void add_matrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

void sub_matrix(int **A, int **B, int **C, int n)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// ------------------ Iterative Multiplication ------------------ //
void iterative_mult(int **A, int **B, int **C, int n)
{
    // C must be zero-initialized or cleared before calling
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
        {
            int aik = A[i][k];
            for (int j = 0; j < n; j++)
                C[i][j] += aik * B[k][j];
        }
}

// ------------------ Divide and Conquer ------------------ //
void divide_and_conquer_mult(int **A, int **B, int **C, int n)
{
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }
    int k = n / 2;

    // Submatrices
    int **A11 = allocate_matrix(k), **A12 = allocate_matrix(k), **A21 = allocate_matrix(k), **A22 = allocate_matrix(k),
        **B11 = allocate_matrix(k), **B12 = allocate_matrix(k), **B21 = allocate_matrix(k), **B22 = allocate_matrix(k),
        **C11 = allocate_matrix(k), **C12 = allocate_matrix(k), **C21 = allocate_matrix(k), **C22 = allocate_matrix(k),
        **T = allocate_matrix(k);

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

    // C11 = A11*B11 + A12*B21
    divide_and_conquer_mult(A11, B11, C11, k);
    divide_and_conquer_mult(A12, B21, T, k);
    add_matrix(C11, T, C11, k);

    // C12 = A11*B12 + A12*B22
    divide_and_conquer_mult(A11, B12, C12, k);
    divide_and_conquer_mult(A12, B22, T, k);
    add_matrix(C12, T, C12, k);

    // C21 = A21*B11 + A22*B21
    divide_and_conquer_mult(A21, B11, C21, k);
    divide_and_conquer_mult(A22, B21, T, k);
    add_matrix(C21, T, C21, k);

    // C22 = A21*B12 + A22*B22
    divide_and_conquer_mult(A21, B12, C22, k);
    divide_and_conquer_mult(A22, B22, T, k);
    add_matrix(C22, T, C22, k);

    // Combine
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

    // Free all temporaries
    free_matrix(A11, k); free_matrix(A12, k); free_matrix(A21, k); free_matrix(A22, k);
    free_matrix(B11, k); free_matrix(B12, k); free_matrix(B21, k); free_matrix(B22, k);
    free_matrix(C11, k); free_matrix(C12, k); free_matrix(C21, k); free_matrix(C22, k);
    free_matrix(T, k);
}

// ------------------ Strassen ------------------ //
void strassen_mult(int **A, int **B, int **C, int n)
{
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }
    int k = n / 2;

    int **A11 = allocate_matrix(k), **A12 = allocate_matrix(k), **A21 = allocate_matrix(k), **A22 = allocate_matrix(k),
        **B11 = allocate_matrix(k), **B12 = allocate_matrix(k), **B21 = allocate_matrix(k), **B22 = allocate_matrix(k);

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

    int **M1 = allocate_matrix(k), **M2 = allocate_matrix(k), **M3 = allocate_matrix(k),
        **M4 = allocate_matrix(k), **M5 = allocate_matrix(k), **M6 = allocate_matrix(k),
        **M7 = allocate_matrix(k);
    int **T1 = allocate_matrix(k), **T2 = allocate_matrix(k);

    // M1 = (A11 + A22) * (B11 + B22)
    add_matrix(A11, A22, T1, k);
    add_matrix(B11, B22, T2, k);
    strassen_mult(T1, T2, M1, k);

    // M2 = (A21 + A22) * B11
    add_matrix(A21, A22, T1, k);
    strassen_mult(T1, B11, M2, k);

    // M3 = A11 * (B12 - B22)
    sub_matrix(B12, B22, T1, k);
    strassen_mult(A11, T1, M3, k);

    // M4 = A22 * (B21 - B11)
    sub_matrix(B21, B11, T1, k);
    strassen_mult(A22, T1, M4, k);

    // M5 = (A11 + A12) * B22
    add_matrix(A11, A12, T1, k);
    strassen_mult(T1, B22, M5, k);

    // M6 = (A21 - A11) * (B11 + B12)
    sub_matrix(A21, A11, T1, k);
    add_matrix(B11, B12, T2, k);
    strassen_mult(T1, T2, M6, k);

    // M7 = (A12 - A22) * (B21 + B22)
    sub_matrix(A12, A22, T1, k);
    add_matrix(B21, B22, T2, k);
    strassen_mult(T1, T2, M7, k);

    int **C11 = allocate_matrix(k), **C12 = allocate_matrix(k), **C21 = allocate_matrix(k), **C22 = allocate_matrix(k);

    // C11 = M1 + M4 - M5 + M7
    add_matrix(M1, M4, T1, k);
    sub_matrix(T1, M5, T2, k);
    add_matrix(T2, M7, C11, k);

    // C12 = M3 + M5
    add_matrix(M3, M5, C12, k);

    // C21 = M2 + M4
    add_matrix(M2, M4, C21, k);

    // C22 = M1 - M2 + M3 + M6
    sub_matrix(M1, M2, T1, k);
    add_matrix(T1, M3, T2, k);
    add_matrix(T2, M6, C22, k);

    // Combine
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

    // Free temporaries
    free_matrix(A11, k); free_matrix(A12, k); free_matrix(A21, k); free_matrix(A22, k);
    free_matrix(B11, k); free_matrix(B12, k); free_matrix(B21, k); free_matrix(B22, k);
    free_matrix(M1, k); free_matrix(M2, k); free_matrix(M3, k); free_matrix(M4, k);
    free_matrix(M5, k); free_matrix(M6, k); free_matrix(M7, k);
    free_matrix(T1, k); free_matrix(T2, k);
    free_matrix(C11, k); free_matrix(C12, k); free_matrix(C21, k); free_matrix(C22, k);
}

// ------------------ Helper ------------------ //
int is_power_of_two(int x)
{
    return x > 0 && (x & (x - 1)) == 0;
}

// ------------------ Main ------------------ //
int main()
{
    srand((unsigned)time(NULL));
    FILE *fp = fopen("matrix_times.csv", "w");
    if (!fp)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }
    fprintf(fp, "Size,Iterative,DivideAndConquer,Strassen\n");

    for (int exp = 0; exp <= 7; exp++) // from 1x1 up to 128x128
    {
        int n = 1 << exp;
        if (!is_power_of_two(n)) continue; // just a safeguard (not necessary here)
        printf("\nMatrix Size: %d x %d\n", n, n);

        int **A = allocate_matrix(n);
        int **B = allocate_matrix(n);
        fill_random(A, n);
        fill_random(B, n);

        // Use separate C matrices so algorithms don't interfere
        int **C1 = allocate_matrix(n);
        int **C2 = allocate_matrix(n);
        int **C3 = allocate_matrix(n);

        clock_t start, end;
        double t1, t2, t3;

        start = clock();
        iterative_mult(A, B, C1, n);
        end = clock();
        t1 = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Iterative: %.6f sec\n", t1);

        start = clock();
        divide_and_conquer_mult(A, B, C2, n);
        end = clock();
        t2 = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Divide & Conquer: %.6f sec\n", t2);

        start = clock();
        strassen_mult(A, B, C3, n);
        end = clock();
        t3 = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Strassen: %.6f sec\n", t3);

        fprintf(fp, "%d,%.6f,%.6f,%.6f\n", n, t1, t2, t3);

        free_matrix(A, n);
        free_matrix(B, n);
        free_matrix(C1, n);
        free_matrix(C2, n);
        free_matrix(C3, n);
    }

    fclose(fp);
    printf("\nResults written to matrix_times.csv\n");
    return 0;
}