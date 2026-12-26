#include <stdio.h>

#define MAX 128

int read_matrix(int m[MAX][MAX], int *rows, int *cols)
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
            if (scanf("%d", &m[i][j]) != 1) {
                printf("Invalid element.\n");
                return 0;
            }
        }
    }
    return 1;
}

int check_row(const int m[MAX][MAX], int row, int cols, int val)
{

    int min = val;
    for(int i = 0; i < cols; ++i)
    {
        if(m[row][i] < min) min = m[row][i];
    }

    return min == val;
}

int check_col(const int m[MAX][MAX], int col, int rows, int val)
{

    int max = val;
    for(int i = 0; i < rows; ++i)
    {
        if(m[i][col] > max) max = m[i][col];
    }

    return max == val;
}


int main(void)
{

    int matrix[MAX][MAX];
    int rows, cols;
    
    if(read_matrix(matrix, &rows, &cols) != 1) return 1;

    // Has a saddle
    int has_saddle = 0;
    
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            if(check_row(matrix, i, cols, matrix[i][j]) && check_col(matrix, j, rows, matrix[i][j]))
            {
                has_saddle = 1;
                goto label;
            }
        }
    }

label:
    has_saddle && puts("Has saddle");
    !has_saddle && puts("Doesn't have a saddle");
    
    return 0;
}
