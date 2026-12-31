#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global counter for extra memory
static size_t bytes_allocated = 0;

void *my_malloc(size_t size);
double **allocat_Matrix(int n);
void free_matrix(double **M, int n);
void fill_matrix(double **M, int n);
void copy_row(double **m, double *temp, int row, int n);
void multiply_inplace(double **A, double **B, int n);
void print_matrix(double **M, int n);

int main() {
    int n;

    printf("Enter the size of the matrix: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
    printf("Invalid matrix size \n");
    return 1;
}
  
    // ALLOCATION PART
    printf("\n====== Matrix A Allocation ======\n");
    double **A = allocat_Matrix(n);
    if (A == NULL)
    {
        printf(" allcotion not valid ! \n");
        return 1;
    }
    
    fill_matrix(A, n);

    printf("\n====== Matrix B Allocation ======\n");
    double **B = allocat_Matrix(n);
      if (B == NULL)
    {
        printf(" allcotion not valid ! \n");
        free_matrix(A, n);
        return 1;
    }
    
    fill_matrix(B, n);

    bytes_allocated = 0;

    clock_t start = clock();
    multiply_inplace(A, B, n);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n====== Matrix A (Result) ======\n");
    print_matrix(A, n);
    printf("Size n = %d | Time = %.6f seconds | Extra Memory = %zu bytes\n",
           n, time_taken, bytes_allocated);

    free_matrix(A, n);
    free_matrix(B, n);

    return 0;
}

void *my_malloc(size_t size) {
    bytes_allocated += size;
    return malloc(size);
}

double **allocat_Matrix(int n) {
    double **M = (double **)malloc((size_t)n * sizeof(double *));
    if (M == NULL) return NULL;

    for (int i = 0; i < n; i++) {
        M[i] = (double *)malloc((size_t)n * sizeof(double));
        if (M[i] == NULL) {
            free_matrix(M, i);
            return NULL;
        }
    }
    return M;
}

void fill_matrix(double **M, int n) {
    if (M == NULL) {
        printf("======== THE ALLOCATION FAILED =======\n");
        return;
    }

    printf("Enter the elements:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%lf", &M[i][j]);
        }
        printf("\n");
    }
}


void print_matrix(double **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%.2f\t", M[i][j]);
        }
        printf("\n");
    }
}


void copy_row(double **M, double *temp, int row, int n) {
    for (int j = 0; j < n; j++) {
        M[row][j] = temp[j];
    }
}

void multiply_inplace(double **A, double **B, int n) {
    double *temp = (double *)my_malloc((size_t)n * sizeof(double));
    if (temp == NULL) {
        printf(" allocation is not valid \n");
        return;
    }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        double sum = 0.0;
        for (int k = 0; k < n; k++) {
            sum += A[i][k] * B[k][j];
        }
        temp[j] = sum;
    }
    // 2. copy temp into row i of A
     copy_row(A, temp, i, n);
}
    free(temp);
}

void free_matrix(double **M, int n) {
    if (M == NULL) return;
    for (int i = 0; i < n; i++) {
        free(M[i]);
    }
    free(M);
}