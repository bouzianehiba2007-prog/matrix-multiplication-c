#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global counter for extra memory
static size_t bytes_allocated = 0;

void *my_malloc(size_t size);
double **allocat_Matrix(int n);
double **allocate_matrix_counted(int n);
void free_matrix(double **M, int n);
void fill_random(double **M, int n);
void multiply_naive(double **A, double **B, double **C, int n);
void print_matrix(double **M, int n);

int main() {
    srand(time(NULL)); // Seed the random generator once

    int n;
    printf("Enter the size of the matrix: ");
    scanf("%d", &n);

    // ALLOCATION PART
    double **A = allocat_Matrix(n);
    fill_random(A, n);
    if (n <= 10) {
        printf("\n====== Matrix A ======\n");
        print_matrix(A, n);
    }

    double **B = allocat_Matrix(n);
    fill_random(B, n);
    if (n <= 10) {
        printf("\n====== Matrix B ======\n");
        print_matrix(B, n);
    }

    // Count extra memory allocated for C
    bytes_allocated = 0;
    double **C = allocate_matrix_counted(n);

    clock_t start = clock();
    multiply_naive(A, B, C, n);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    if (n <= 10) {
        printf("\n====== Matrix C ======\n");
        print_matrix(C, n);
    }

    printf("\nSize n = %d | Time = %.6f seconds | Extra Memory = %zu bytes\n",
           n, time_taken, bytes_allocated);

    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(C, n);

    return 0;
}

void *my_malloc(size_t size) {
    bytes_allocated += size;
    return malloc(size);
}

double **allocat_Matrix(int n) {
    double **M = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++)
        M[i] = (double *)malloc(n * sizeof(double));
    return M;
}

double **allocate_matrix_counted(int n) {
    double **M = (double **)my_malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++)
        M[i] = (double *)my_malloc(n * sizeof(double));
    return M;
}

void free_matrix(double **M, int n) {
    for (int i = 0; i < n; i++)
        free(M[i]);
    free(M);
}

void fill_random(double **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            M[i][j] = rand() % 10;
        }
    }
}

void multiply_naive(double **A, double **B, double **C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

void print_matrix(double **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%4.0f ", M[i][j]);
        }
        printf("\n");
    }
}