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

int main(void)
{
    int matrix[MAX][MAX];
    int rows,cols;

    if(read_matrix(matrix,&rows,&cols) != 1) return 1;

    int res[MAX*MAX];
    int iter = 0;
    for(int i = cols - 1; i > -rows; --i)
    {
        for(int r = 0; r < rows; ++r)
        {
            int c = i + r;
            if(c >= 0 && c < cols)
                res[iter++] = matrix[r][c];
        }

    }

    for(int i = 0; i < iter; ++i) printf("%d ", res[i]);
    return 0;
}
