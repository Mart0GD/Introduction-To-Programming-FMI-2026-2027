#include <stdio.h>
#include <stdlib.h>

/*
Да се напише програма, която от даден масив получава нов, съдържащ всички елементи на първия,
подредени в нарастващ ред и без повторения.
*/

void free_matrix(int*** matrix, int r)
{
    int ** tmp = *matrix;
    
    for(int i = 0; i < r; ++i)
    {
        free(tmp[i]);
    }

    free(*matrix);
    *matrix = NULL;
}

int **read_matrix(r,c)
{
    int **matrix = (int**)malloc(sizeof(int*) * r);
    if(!matrix) return NULL;
    
    for(int i = 0; i < r; ++i)
    {
        matrix[i] = (int*)malloc(sizeof(int) * c);
        if(!matrix[i])
        {
            free_matrix(&matrix,i);
            return NULL;
        }
    }

    for(int i = 0; i < r; ++i)
    {
        for(int j = 0; j < c; ++j)
        {    
            if(scanf("%d", &matrix[i][j]) != 1)
            {
                free_matrix(&matrix, r);
                return NULL;
            }
        }    
    }

    return matrix;
}

int main(void)
{
    int r,c;
    printf("Insert rows and cols: ");
    if(scanf("%d %d", &r, &c) != 2)
    {
        puts("Invalid data!");
        return 1;
    }

    int number;
    printf("Insert number to find: ");
    if(scanf("%d", &number) != 1)
    {
        puts("Invalid data!");
        return 1;
    }
        
    int **matrix = read_matrix(r,c);
    if(!matrix)
    {
        return 1;
    }
    
    int row = 0;
    int col = c - 1;

    int found = 0;
    while(row < r && col >= 0)
    {
        int elem = matrix[row][col];
        
        if(elem == number)
        {
            found = 1;
            break;
        }
        else if(elem < number) col--;
        else row++;
    }

    found && puts("Yes");
    !found && puts("No");
    
    free_matrix(&matrix,r);
}
