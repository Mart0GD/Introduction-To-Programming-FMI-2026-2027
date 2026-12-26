#include <stdio.h>


void read(int matrix[][128], size_t *rows, size_t *cols)
{
    int check = scanf("%zu %zu", rows, cols);
    if(check != 2)
    {
        puts("Invalid data!");
        return;
    }

    for(size_t r = 0; r < *rows; ++r)
    {
        for(size_t c = 0; c < *cols; ++c)
        {
            check = scanf("%d", &matrix[r][c]);
            if(check != 1)
            {
                puts("Invalid data!");
                return;
            }
        }
    }
}

int contains(const int matrix[128][128], int row, int colum_size, int value)
{
    for(int i = 0; i < colum_size; ++i)
    {
        if(matrix[row][i] == value) return 1;
    }

    return 0;
}

int matching_rows(const int matrix[][128], int r, int c)
{
    for(int ri = 0; ri < r; ++ri)
    {
        for(int cr = ri + 1; cr < r; ++cr)
        {
            int matches = 1;
            for(int ci = 0; ci < c; ++ci)
            {
                if(!contains(matrix, cr, c, matrix[ri][ci]))
                {
                    matches = 0;
                    break;
                }
            }

            if(matches) return 1;
        }
    }

    return 0;
}

int is_min_in_row(const int matrix[128][128], int ri, int size, int elem)
{
    
    for(int i = 0; i < size; ++i)
    {
        if(matrix[ri][i] < elem) return 0;
    }

    return 1;
}

int is_max_in_cols(const int matrix[128][128], int ci, int size, int elem)
{
    
    for(int i = 0; i < size; ++i)
    {
        if(matrix[i][ci] > elem) return 0;
    }

    return 1;
}

int has_saddle_point(const int matrix[128][128], int r, int c)
{
    for(int ri = 0; ri < r; ++ri)
    {
        for(int ci = 0; ci < c; ++ci)
        {
            int elem = matrix[ri][ci];

            int min = is_min_in_row(matrix, ri, c, elem);
            int max = is_max_in_cols(matrix, ci, r, elem);

            if(min && max) return 1;
        }
    }

    return 0;
}

int unique_rows(const int matrix[9][9])
{
    // 1 2 3 4 4 6 7 8 9
    // 0 0 0 0 0 0 0 0 0
    // 1 1 1 1


    // 0 1 2 3 4 5 6 7 8 9 10
    // 0 0 0 0 0 0 0 0 0 0 0
    
    int arr[10] = {0};

    for(int ri = 0; ri < 9; ++ri)
    {
        for(int i = 0; i < 10; ++i) arr[i] = 0;
        
        for(int ci = 0; ci < 9; ++ci)
        {
            if(arr[matrix[ri][ci]] == 1) return 0;
            matrix[ri][ci] = 1;
        }
    }

    return 1;
}    


int unique_cols(const int matrix[9][9])
{
    // 1 2 3 4 4 6 7 8 9
    // 0 0 0 0 0 0 0 0 0
    // 1 1 1 1


    // 0 1 2 3 4 5 6 7 8 9 10
    // 0 0 0 0 0 0 0 0 0 0 0
    
    int arr[10] = {0};

    for(int ci = 0; ci < 9; ++ci)
    {
        for(int i = 0; i < 10; ++i) arr[i] = 0;
        
        for(int ri = 0; ri < 9; ++ri)
        {
            if(arr[matrix[ri][ci]] == 1) return 0;
            matrix[ri][ci] = 1;
        }
    }

    return 1;
}    

int valid_cells(const int matrix[9][9])
{
    int arr[10] = {0};
    
    for(int r = 0; r < 9; r+= 3)
    {
        for(int c = 0; c < 9; c+=3)
        {
            for(int i = 0; i < 10; ++i) arr[i] = 0;
            
            for(int ri = r; ri < r + 3; ++ri)
            {
                for(int ci = c; ci < c + 3; ++ci)
                {
                    if(arr[matrix[ri][ci]] == 1) return 0;
                    arr[matrix[ri][ci]] = 1;
                }
            }
        }
    }
}

int is_valid_sudoku(const int matrix[9][9])
{
    return unique_rows(matrix) && unique_cols(matrix) && valid_cells(matrix);
}

int main(void)
{
    int matrix[9][9];
    int r,c;

    read(matrix, &r, &c);
    int res = is_valid_sudoku(matrix, r, c);
}


/*
*    1 2 3 4 5 6 7 8 9
*    3 1 2 6 4 5 9 7 8
     2 3 1 5 6 4 8 9 7
*
*/
