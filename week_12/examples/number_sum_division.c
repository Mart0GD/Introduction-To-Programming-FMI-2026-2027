#include <stdio.h>
#include <stdlib.h>

void print(const int* number, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d", number[i]);
        if (i + 1 < size) printf(" + ");
    }
    printf("\n");
}

static void divide_number_rec(int n, int* res, int pos)
{
    if (n == 0)
    {
        print(res, pos);
    }
    else
    {
        for (int i = n; i > 0; i--)
        {
            res[pos] = i;

            // Събираемите са в ненарастващ ред, за да няма повторения
            if (pos == 0 || res[pos] <= res[pos - 1]) divide_number_rec(n - i, res, pos + 1);
        }
    }
}

void divide_number(int n)
{
    if (n <= 0) return;

    int* res = malloc((size_t)n * sizeof *res);
    if (!res)
    {
        fprintf(stderr, "Error: cannot allocate memory!\n");
        return;
    }

    divide_number_rec(n, res, 0);
    free(res);
}

int main(void)
{
    divide_number(5);
    return 0;
}
