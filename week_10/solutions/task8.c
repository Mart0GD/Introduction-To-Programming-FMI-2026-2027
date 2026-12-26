#include "common.h"

int main(void)
{
    int num;
    printf("Insert number: ");
    if(scanf("%d", &num) != 1)
    {
        puts("Invalid data!");
        return 1;
    }

    int rows,cols;
    printf("Insert rows and cols: ");
    if(scanf("%d %d", &rows, &cols) != 2)
    {
        puts("Invalid data!");
        return 1;
    }

    int **matrix = read_matrix(rows,cols);

    int row = 0;
    int col = cols - 1;
    int found = 0;

    while(row < rows && col >= 0)
    {
        int elem = matrix[row][col];

        if(elem < num) ++row;
        else if (elem > num) --col;
        else
        {
            found = 1;
            break;
        }
    }

    found && puts("Yes");
    !found && puts("No");
    return 0;
}
