#include <stdio.h>

#define ROWS 2
#define COLS 2


void read_matrix(int matrix[][COLS], unsigned rows, unsigned cols);

// "Модерен" начин (C99+) за подаване на матрица на функция
void read_matrix_new(int rows, int cols, int matrix[rows][cols]);
//void read_matrix_new(int rows, int cols, int (*)[cols]); --> редовете нямат значение

int main(){

    int matrix[ROWS][COLS];

    read_matrix(matrix, ROWS, COLS);

    return 0;
}


void read_matrix(int matrix[][COLS], unsigned rows, unsigned cols){

    for (unsigned y = 0; y < rows; y++)
    {
        for (unsigned x = 0; x < cols; x++)
        {
            scanf("%d", &matrix[y][x]);

            /*
                Компилаторът превръща matrix[y][x] в:

                *(*(matrix + y) + x)

                Но на компилатора му трябва COLS, за да знае колко е голям
                един ред, така че отместването за y е:

                y * COLS * sizeof(int) байта

                Т.е. елементът се намира на позиция:

                *((int *)matrix + y * COLS + x)

                Броят на колоните е абсолютно необходим на компилатора.
            */
        }

    }

}
