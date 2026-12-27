#include <stdio.h>

#define FIB_MAX 93      // Най-голямото n, за което резултатът се побира в 64-битов size_t

size_t fib_rec(size_t n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;

    return fib_rec(n - 1) + fib_rec(n - 2);
}

static size_t cache[FIB_MAX + 1];       // Глобалните масиви в C се нулират автоматично

size_t fib_memo(size_t n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;

    // Предпазва от излизане извън масива
    if (n > FIB_MAX)
    {
        fprintf(stderr, "Error: n cannot be bigger than %d!\n", FIB_MAX);
        return 0;
    }

    // Проверка в изчислените (никога няма да е нула, защото горе я улавяме)
    size_t result = cache[n] == 0
        ? fib_memo(n - 1) + fib_memo(n - 2)
        : cache[n];

    cache[n] = result;  // Запазваме в кеша

    return result;
}

size_t fib_itt(size_t n)
{
    size_t f1 = 1, f2 = 0;
    size_t tmp;
    while (n--)
    {
        tmp = f1;

        f1 = f1 + f2;
        f2 = tmp;
    }

    return f2;
}

int main(void)
{
    printf("%zu\n", fib_memo(50));
    return 0;
}
