#include <stdio.h>
#include <stdlib.h>

static void read_array(int *arr, int size)
{
    if(!arr) return;

    printf("Insert array data: ");
    for(int i = 0; i < size; ++i)
    {
        if(scanf("%d", &arr[i]) != 1)
        {    
            puts("Error!");
            return;
        }    
    }
}

static void free_matrix(int ***matrix, int size)
{
    int **tmp = *matrix;

    for(int i = 0; i < size; ++i)
    {
        free(tmp[i]);
    }

    free(*matrix);
    *matrix = NULL;
}

static int** read_matrix(int r, int c)
{
    int **matrix = (int**)malloc(sizeof(int*) * r);
    if(!matrix) return matrix;

    for(int i = 0; i < r; ++i)
    {
        matrix[i] = (int*)malloc(c * sizeof(int));
        if(matrix[i] == NULL)
        {
            free_matrix(&matrix, i);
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



static void sort(int *arr, int size)
{
    // Insertion sort
    for(int i = 1; i < size; ++i)
    {
        int elem = arr[i];
        int pos = i;
        while(pos > 0 && elem < arr[pos - 1])
        {
            arr[pos] = arr[pos - 1];
            pos--;
        }
        arr[pos] = elem;
    }
}


static void sort_des(int *arr, int size)
{
    // Insertion sort
    for(int i = 1; i < size; ++i)
    {
        int elem = arr[i];
        int pos = i;
        while(pos > 0 && elem > arr[pos - 1])
        {
            arr[pos] = arr[pos - 1];
            pos--;
        }
        arr[pos] = elem;
    }
}

static void print_matrix(int **matrix, int rows, int cols)
{   
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }

}
