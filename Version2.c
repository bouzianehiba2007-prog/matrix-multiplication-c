#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global counter for extra memory
static size_t bytes_allocated = 0;

double **allocat_Matrix(int n);
double **alloc_matrix_zero(int n);
void free_matrix(double **M, int n);
void fill_random(double **M, int n);
void multiply_swap(double **A, double **B, double **C, int n);
void print_matrix(double **M, int n);

int main() {
    srand(time(NULL)); 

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
    double **C = alloc_matrix_zero(n);

    clock_t start = clock();
    multiply_swap(A, B, C, n);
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

double **allocat_Matrix(int n) {
    double **M = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++)
        M[i] = (double *)malloc(n * sizeof(double));
    return M;
}

double **alloc_matrix_zero(int n) {
    bytes_allocated += n * sizeof(double *); // Count row pointers
    double **M = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        bytes_allocated += n * sizeof(double); // Count row elements
        M[i] = (double *)calloc(n, sizeof(double));
    }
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

void multiply_swap(double **A, double **B, double **C, int n) {
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            double r = A[i][k];
            for (int j = 0; j < n; j++) {
                C[i][j] += r * B[k][j];
            }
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