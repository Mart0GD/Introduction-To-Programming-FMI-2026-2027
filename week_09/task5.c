#include <stdio.h>

#define SIZE 9

int read_board(int b[SIZE][SIZE])
{
    printf("Enter the 9x9 board (row by row):\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (scanf("%d", &b[i][j]) != 1 || b[i][j] < 1 || b[i][j] > 9) {
                printf("Invalid element.\n");
                return 0;
            }
        }
    }
    
    return 1;
}

int check_rows(int board[SIZE][SIZE])
{
    int seen[SIZE + 1];

    for(int row = 0; row < SIZE; ++row)
    {
        for(int i = 0; i <= SIZE; ++i)
            seen[i] = 0;
        
        for(int col = 0; col < SIZE; ++col)
        {
            if(seen[board[row][col]]) return 0;

            seen[board[row][col]] = 1;
        }
    }

    return 1;
}

int check_cols(int board[SIZE][SIZE])
{
    int seen[SIZE + 1];

    for(int col = 0; col < SIZE; ++col)
    {
        for(int i = 0; i <= SIZE; ++i)
            seen[i] = 0;
        
        for(int row = 0; row < SIZE; ++row)
        {
            if(seen[board[row][col]]) return 0;

            seen[board[row][col]] = 1;
        }
    }

    return 1;
}

int check_boxes(int board[SIZE][SIZE])
{
    int seen[SIZE + 1];
    
    for(int box_row = 0; box_row < SIZE; box_row += 3)
    {
        for(int box_col = 0; box_col < SIZE; box_col += 3)
        {
            for(int i = 0; i <= SIZE; ++i) seen[i] = 0;

            for(int r = box_row; r < box_row + 3; ++r)
            {
                for(int c = box_col; c < box_col + 3; ++c)
                {
                    if(seen[board[r][c]]) return 0;
                    seen[board[r][c]] = 1;
                }
            }
        }
    }

    return 1;
}

int main(void)
{
    int board[SIZE][SIZE];

    if (!read_board(board))
        return 1;

    if (check_rows(board) && check_cols(board) && check_boxes(board))
        printf("Valid sudoku board.\n");
    else
        printf("Invalid sudoku board.\n");

    return 0;
}
