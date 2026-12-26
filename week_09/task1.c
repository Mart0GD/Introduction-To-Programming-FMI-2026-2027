#include <stdio.h>

#define MAX 10

int read_matrix(double m[MAX][MAX], int *rows, int *cols)
{
    int i, j;

    printf("Enter number of rows and columns (max %d): ", MAX);
    if (scanf("%d %d", rows, cols) != 2 ||
        *rows < 1 || *rows > MAX || *cols < 1 || *cols > MAX) {
        printf("Invalid dimensions.\n");
        return 0;
    }

    printf("Enter %d elements (row by row):\n", *rows * *cols);
    for (i = 0; i < *rows; i++) {
        for (j = 0; j < *cols; j++) {
            if (scanf("%lf", &m[i][j]) != 1) {
                printf("Invalid element.\n");
                return 0;
            }
        }
    }
    return 1;
}

void print_matrix(double m[MAX][MAX], int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%10.2f", m[i][j]);
        }
        printf("\n");
    }
}

void add_matrix(double a[MAX][MAX], double b[MAX][MAX], double r[MAX][MAX],
                int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            r[i][j] = a[i][j] + b[i][j];
}

void sub_matrix(double a[MAX][MAX], double b[MAX][MAX], double r[MAX][MAX],
                int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            r[i][j] = a[i][j] - b[i][j];
}

void transpose_matrix(double a[MAX][MAX], double r[MAX][MAX],
                      int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            r[j][i] = a[i][j];
}

void multiply_matrix(double a[MAX][MAX], double b[MAX][MAX], double r[MAX][MAX],
                     int rows1, int cols1, int cols2)
{
    int i, j, k;

    for (i = 0; i < rows1; i++) {
        for (j = 0; j < cols2; j++) {
            r[i][j] = 0;
            for (k = 0; k < cols1; k++)
                r[i][j] += a[i][k] * b[k][j];
        }
    }
}

int main(void)
{
    double a[MAX][MAX], b[MAX][MAX], r[MAX][MAX];
    int rows1, cols1, rows2, cols2;
    char cmd;
    int c;

    printf("Commands: p (print), + (add), - (subtract),\n");
    printf("          ~ (transpose), * (multiply), e (exit)\n");

    while (1) {
        printf("\nCommand: ");
        if (scanf(" %c", &cmd) != 1)
            break;

        if (cmd == 'e' || cmd == 'E') {
            printf("Program finished.\n");
            break;
        }
        else if (cmd == 'p') {
            if (read_matrix(a, &rows1, &cols1)) {
                print_matrix(a, rows1, cols1);
            }
        }
        else if (cmd == '~') {
            if (read_matrix(a, &rows1, &cols1)) {
                transpose_matrix(a, r, rows1, cols1);
                printf("Transposed matrix:\n");
                print_matrix(r, cols1, rows1);
            }
        }
        else if (cmd == '+' || cmd == '-' || cmd == '*') {
            printf("First matrix:\n");
            if (read_matrix(a, &rows1, &cols1)) {
                printf("Second matrix:\n");
                if (read_matrix(b, &rows2, &cols2)) {
                    if (cmd == '*') {
                        if (cols1 != rows2) {
                            printf("Error: columns of the first matrix must equal "
                                   "rows of the second.\n");
                        } else {
                            multiply_matrix(a, b, r, rows1, cols1, cols2);
                            printf("Result:\n");
                            print_matrix(r, rows1, cols2);
                        }
                    } else {
                        if (rows1 != rows2 || cols1 != cols2) {
                            printf("Error: matrices must have the same "
                                   "dimensions.\n");
                        } else {
                            if (cmd == '+')
                                add_matrix(a, b, r, rows1, cols1);
                            else
                                sub_matrix(a, b, r, rows1, cols1);
                            printf("Result:\n");
                            print_matrix(r, rows1, cols1);
                        }
                    }
                }
            }
        }
        else {
            printf("Unknown command '%c'.\n", cmd);
        }

        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    return 0;
}
