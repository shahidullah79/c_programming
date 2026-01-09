/*
 * Week 2 Project 4: Matrix Calculator
 * Demonstrates: 2D arrays, matrix operations, nested loops
 */

#include <stdio.h>

#define MAX_SIZE 10

void read_matrix(int matrix[][MAX_SIZE], int rows, int cols, const char *name) {
    printf("Enter elements for %s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s[%d][%d]: ", name, i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}

void print_matrix(int matrix[][MAX_SIZE], int rows, int cols, const char *name) {
    printf("\n%s:\n", name);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%5d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int a[][MAX_SIZE], int b[][MAX_SIZE], 
                  int result[][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void subtract_matrices(int a[][MAX_SIZE], int b[][MAX_SIZE], 
                       int result[][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] - b[i][j];
        }
    }
}

void multiply_matrices(int a[][MAX_SIZE], int b[][MAX_SIZE], 
                       int result[][MAX_SIZE], 
                       int rows_a, int cols_a, int cols_b) {
    for (int i = 0; i < rows_a; i++) {
        for (int j = 0; j < cols_b; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cols_a; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transpose_matrix(int matrix[][MAX_SIZE], int transposed[][MAX_SIZE], 
                      int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int choice;
    int matrix_a[MAX_SIZE][MAX_SIZE];
    int matrix_b[MAX_SIZE][MAX_SIZE];
    int result[MAX_SIZE][MAX_SIZE];
    int rows_a, cols_a, rows_b, cols_b;
    
    printf("=== Matrix Calculator ===\n");
    
    do {
        printf("\n1. Add Matrices\n");
        printf("2. Subtract Matrices\n");
        printf("3. Multiply Matrices\n");
        printf("4. Transpose Matrix\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:  // Addition
                printf("Enter dimensions for matrix A (rows cols): ");
                scanf("%d %d", &rows_a, &cols_a);
                read_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                
                printf("Enter dimensions for matrix B (rows cols): ");
                scanf("%d %d", &rows_b, &cols_b);
                
                if (rows_a != rows_b || cols_a != cols_b) {
                    printf("Error: Matrices must have same dimensions for addition!\n");
                    break;
                }
                
                read_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                add_matrices(matrix_a, matrix_b, result, rows_a, cols_a);
                
                print_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                print_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                print_matrix(result, rows_a, cols_a, "Result (A + B)");
                break;
                
            case 2:  // Subtraction
                printf("Enter dimensions for matrix A (rows cols): ");
                scanf("%d %d", &rows_a, &cols_a);
                read_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                
                printf("Enter dimensions for matrix B (rows cols): ");
                scanf("%d %d", &rows_b, &cols_b);
                
                if (rows_a != rows_b || cols_a != cols_b) {
                    printf("Error: Matrices must have same dimensions for subtraction!\n");
                    break;
                }
                
                read_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                subtract_matrices(matrix_a, matrix_b, result, rows_a, cols_a);
                
                print_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                print_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                print_matrix(result, rows_a, cols_a, "Result (A - B)");
                break;
                
            case 3:  // Multiplication
                printf("Enter dimensions for matrix A (rows cols): ");
                scanf("%d %d", &rows_a, &cols_a);
                read_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                
                printf("Enter dimensions for matrix B (rows cols): ");
                scanf("%d %d", &rows_b, &cols_b);
                
                if (cols_a != rows_b) {
                    printf("Error: Columns of A must equal rows of B for multiplication!\n");
                    break;
                }
                
                read_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                multiply_matrices(matrix_a, matrix_b, result, rows_a, cols_a, cols_b);
                
                print_matrix(matrix_a, rows_a, cols_a, "Matrix A");
                print_matrix(matrix_b, rows_b, cols_b, "Matrix B");
                print_matrix(result, rows_a, cols_b, "Result (A * B)");
                break;
                
            case 4:  // Transpose
                printf("Enter dimensions for matrix (rows cols): ");
                scanf("%d %d", &rows_a, &cols_a);
                read_matrix(matrix_a, rows_a, cols_a, "Matrix");
                transpose_matrix(matrix_a, result, rows_a, cols_a);
                
                print_matrix(matrix_a, rows_a, cols_a, "Original Matrix");
                print_matrix(result, cols_a, rows_a, "Transposed Matrix");
                break;
                
            case 5:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 5);
    
    return 0;
}
