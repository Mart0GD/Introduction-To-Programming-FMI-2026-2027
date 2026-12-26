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

int contains(int m[MAX][MAX], int r, int cols, int val)
{
    for(int i = 0; i < cols; ++i)
    {
        if(m[r][i] == val) return 1;
    }

    return 0;
}

int main(void)
{
    int rows, cols;
    int matrix[MAX][MAX];
    
    if(read_matrix(matrix, &rows, &cols) == 0) return 1;

    int has_matching = 0;
    for(int r = 0; r < rows && !has_matching; ++r)
    {
        for(int i = r + 1; i < rows && !has_matching; ++i)
        {
            has_matching = 1;
            for(int j = 0; j < cols; ++j)
            {
                if(!contains(matrix, i, cols, matrix[r][j]))
                {
                    has_matching = 0;
                    break;
                }
            }

        }
    }    

    has_matching && puts("Yes");
    !has_matching && puts("No");
    return 0;
}    
