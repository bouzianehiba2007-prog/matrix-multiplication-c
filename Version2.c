#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global counter for extra memory
static size_t bytes_allocated = 0;

void *my_malloc(size_t size);

double **allocat_Matrix(int n);

double **alloc_matrix_zero(int n);

void free_matrix(double **M, int n);

void fill_matrix(double **M, int n);

void multiply_naive(double **A, double **B, double **C, int n);

void print_matrix(double **M, int n);

int main(){
int n;

printf("Enter the size of the matrix:");
scanf("%d", &n);

//ALLLOCATION PART
printf("\n====== Matrix A Allocation ======\n");
double  **A = allocat_Matrix(n); 
fill_matrix(A , n);

printf("\n====== Matrix B Allocation ======\n");
double  **B = allocat_Matrix(n); 
fill_matrix(B , n);


// Count extra memory allocated for C
    bytes_allocated = 0;
    double **C = alloc_matrix_zero(n);

clock_t start = clock();
multiply_naive(A, B, C, n);
clock_t end = clock();
double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
printf("\n====== Matrix C ======\n");
print_matrix(C , n);
printf("Size n = %d | Time = %.6f seconds | Extra Memory = %zu bytes\n",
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

double **allocat_Matrix(int n){
   double **M = (double **)malloc(n * sizeof(double*)) ;
  for (int i = 0; i < n; i++)
    M[i] = (double *)malloc(n * sizeof(double));
  return M; 
}

double **alloc_matrix_zero(int n) {
    double **M = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        bytes_allocated += n * sizeof(double);
        M[i] = (double *)calloc(n, sizeof(double));
    }
    return M;
}

void free_matrix(double **M, int n){
  for (int i = 0; i < n; i++)
    free(M[i]);
  free(M);
}
void fill_matrix(double **M, int n){
  if (M == NULL){
   printf("========THE ALLOCATION FAILD=======");
   return;
  }

   printf("Enter the elements\n");
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      scanf("%lf", &M[i][j]);
    }
    printf("\n");
  } 
}

void multiply_naive(double **A, double **B, double **C, int n){
  for (int i = 0; i < n; i++){
    for(int k = 0; k < n; k++){
       double r = A[i][k];
      for(int j = 0; j < n; j++){
         C[i][j] += r * B[k][j];
         
      }
     
    }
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