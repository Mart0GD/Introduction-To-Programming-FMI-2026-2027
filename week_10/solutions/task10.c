#include "common.h"

int main(void)
{
    printf("Insert rows,cols: ");
    int rows, cols;
    if(scanf("%d %d", &rows, &cols) != 2)
    {
        puts("Invalid data!");
        return 1;
    }

    int *sums = (int*)calloc(rows, sizeof(int));
    if(!sums) return 1;
    
    int **matrix = read_matrix(rows, cols);
    if(!matrix)
    {
        free(sums);
        return 1;
    }

    // Изчисли сумите
    for(int i = 0; i < rows; ++i)
    {
        for(int j = 0; j < cols; ++j)
        {
            sums[i] += matrix[i][j];
        }
    }

    // Сортирай редовете
    for(int i = 1; i < rows; ++i)
    {
        int* row = matrix[i];
        int pos = i;
        int sum = sums[i];
        
        while(pos > 0 && sums[pos - 1] > sum)
        {
            sums[pos] = sums[pos - 1];
            matrix[pos] = matrix[pos - 1];
            --pos;
        }
        sums[pos] = sum;
        matrix[pos] = row;
    }

    // Сгъсти
    for(int i = 0; i < rows - 1; ++i)
    {
        if(sums[i] == sums[i + 1])
        {
            int* row = matrix[i + 1];

            for(int j = i + 1; j < rows - 1; ++j)
            {
                matrix[j] = matrix[j + 1];
                sums[j] = sums[j + 1];
            }

            // освобождаваме паметта
            free(row);
            
            // оправяме броячите
            --rows;
            --i;
        }
    }
            
    print_matrix(matrix, rows, cols);
    
    free_matrix(&matrix, rows);
    free(sums);
    return 0;
}
