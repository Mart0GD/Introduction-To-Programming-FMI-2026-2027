#include <stdio.h>
#include <stdlib.h>

int** allocate_matrix(const int r, const int c);
void  free_matrix(int ***matrix, int rows);

const int ROWS_SIZE = 15;
const int COLS_SIZE = 15;

int main(){

    int **matrix = allocate_matrix(ROWS_SIZE, COLS_SIZE);

    free_matrix(&matrix, ROWS_SIZE);
    return 0;
}

int** allocate_matrix(const int r, const int c){
    
    /*
        Как алокираме памет за редовете?

        Заделяме ROWS_SIZE на брой указатели към цели числа. Това са ROWS_SIZE на брой масиви,
        които ще трябва да заделим индивидуално...

        Имаме: ROWS_SIZE * sizeof(int*) = 15 * 8 байта 
    */

    int **matrix = malloc(r * sizeof(int *));
    if (matrix == NULL) return NULL; //> Задължителна проверка!

    for (int i = 0; i < r; i++) {

    /*
        Заделяме Индивидуални размери за всеки един ред от матрицата,
        не е нужно да са с еднакъв размер стига да има как да го знаем след това при освобождавне 
    */

        matrix[i] = malloc(c * sizeof(int));
        if (matrix[i] == NULL)
        {
            free_matrix(&matrix, i);
            return NULL;
        }

    }

    return matrix;
}


void free_matrix(int ***matrix, int rows) 
{
    // Искаме да работим с истинския указател на матрицата, затова се подава по адрес!
    int **tmp = *matrix;
    if(tmp == NULL) return;

    for(int i = 0; i < rows; ++i)
    {
        free(tmp[i]);
    }

    free(tmp);
    *matrix = NULL;
}
