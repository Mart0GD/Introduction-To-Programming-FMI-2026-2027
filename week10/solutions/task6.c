#include "common.h"
#include <stdlib.h>

int** transpose(int** matrix, int r, int c)
{
    int **transpose = (int**)malloc(sizeof(int*) * c);
    if(!transpose) return NULL;
    
    for(int i = 0; i < c; ++i)
    {
        transpose[i] = (int*)malloc(sizeof(int) * r);
        if(transpose[i] == NULL)
        {
            free_matrix(&transpose,i);
            return NULL;
        }
    }

    for(int i = 0; i < r; ++i)
    {
        for(int j = 0; j < c; ++j)
        {
            transpose[j][i] = matrix[i][j];
        }    
    }
    
    return transpose;
}



int main(void)
{
    int r,c;
    printf("Insert rows and cols: ");

    if(scanf("%d %d", &r, &c) != 2)
    {
        puts("Invalid data!");
        return 0;
    }

    int **matrix = read_matrix(r,c);

    // Sort row wise
    for(int i = 0; i < r; ++i) sort_des(matrix[i], c);

    int **t = transpose(matrix, r, c);
    if(!t)
    {
        free_matrix(&matrix, r);
        return 1;
    }
    
    // Sort row wise the transpose
    for(int i = 0; i < c; ++i) sort_des(t[i], r);

    int **res = transpose(t, c, r);
    if(!res)
    {
        free_matrix(&t,c);
        free_matrix(&matrix,r);
        return 1;
    }

    for(int i = 0; i < r; ++i)
    {
        for(int j = 0; j < c; ++j)
        {
            printf("%d ", res[i][j]);
        }

        putchar('\n');
    }

    
    free_matrix(&matrix, r);
    free_matrix(&t, c);
    free_matrix(&res, r);
    
    return 0;
}
