#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void print(const int* arr, int size)
{
    printf("{ ");
    for (int i = 0; i < size; i++)
    {
        printf("%d", arr[i]);
        if (i + 1 < size) printf(", ");
    }
    printf(" }\n");
}

// Заделя масив от нули; при неуспех извежда съобщение и връща NULL
static int* alloc_array(int size)
{
    int* arr = calloc((size_t)size, sizeof *arr);
    if (!arr)
        fprintf(stderr, "Error: cannot allocate memory!\n");
    return arr;
}

// Пермутации с повторение
// Еднаквите елементи в set трябва да са един до друг (например сортиран масив)
static void permute_multiset_rec(const int* set, int* result, int* used, int u_cnt, int size)
{
    if (u_cnt == size)
    {
        print(result, size);
        return;
    }

    // Допълнителни променливи, които следят кой е последният сменен елемент на това ниво от рекурсията
    bool swapped = false;
    int swapped_el = -1;

    for (int i = 0; i < size; i++)
    {
        // Само ако не е използвано и елементите, които разменяме, са различни
        if (used[i] == 0 && (!swapped || swapped_el != set[i]))
        {
            used[i] = 1;
            result[u_cnt] = set[i];

            swapped = true;
            swapped_el = set[i];

            permute_multiset_rec(set, result, used, u_cnt + 1, size);

            // Връщаме назад, като отмаркираме данните
            used[i] = 0;
        }
    }
}

void permute_multiset(const int* set, int size)
{
    int* res = alloc_array(size);
    int* used = alloc_array(size);

    if (res && used)
        permute_multiset_rec(set, res, used, 0, size);

    free(res);
    free(used);
}

// Пермутации на числата от 1 до n
static void permute_rec(int* result, int* used, int u_cnt, int n)
{
    if (u_cnt == n)
    {
        print(result, n);
        return;
    }

    for (int i = 1; i <= n; i++)
    {
        // Само ако не е използвано
        if (used[i - 1] == 0)
        {
            used[i - 1] = 1;
            result[u_cnt] = i;

            permute_rec(result, used, u_cnt + 1, n);

            // Връщаме назад, като отмаркираме данните
            used[i - 1] = 0;
        }
    }
}

void permute(int n)
{
    int* res = alloc_array(n);
    int* used = alloc_array(n);

    if (res && used)
        permute_rec(res, used, 0, n);

    free(res);
    free(used);
}

// Вариации с повторение
static void variate_rec(const int* set, int* res, int u_cnt, int n, int k)
{
    if (u_cnt >= k)
    {
        print(res, u_cnt);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        res[u_cnt] = set[i];
        variate_rec(set, res, u_cnt + 1, n, k);
    }
}

void variate(const int* set, int n, int k)
{
    int* res = alloc_array(k);

    if (res)
        variate_rec(set, res, 0, n, k);

    free(res);
}

// Вариации без повторение
static void variate_unique_rec(const int* set, int* res, int* used, int u_cnt, int n, int k)
{
    if (u_cnt >= k)
    {
        print(res, u_cnt);
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (used[i] == 0)
        {
            used[i] = 1;

            res[u_cnt] = set[i];
            variate_unique_rec(set, res, used, u_cnt + 1, n, k);

            used[i] = 0;
        }
    }
}

void variate_unique(const int* set, int n, int k)
{
    if (k > n)
    {
        fprintf(stderr, "Invalid data, k cannot be bigger than n!\n");
        return;
    }

    int* res = alloc_array(k);
    int* used = alloc_array(n); // n, а не k: индексира се по елементите на set

    if (res && used)
        variate_unique_rec(set, res, used, 0, n, k);

    free(res);
    free(used);
}

// Комбинации без повторение
static void comb_unique_rec(const int* set, int* res, int after, int pos, int n, int k)
{
    if (pos == k)
    {
        print(res, k);
        return;
    }

    for (int i = after; i < n; i++)
    {
        res[pos] = set[i];
        comb_unique_rec(set, res, i + 1, pos + 1, n, k);
    }
}

void comb_unique(const int* set, int n, int k)
{
    int* res = alloc_array(k);

    if (res)
        comb_unique_rec(set, res, 0, 0, n, k);

    free(res);
}

// Комбинации с повторение
static void comb_rec(const int* set, int* res, int after, int pos, int n, int k)
{
    if (pos == k)
    {
        print(res, k);
        return;
    }

    for (int i = after; i < n; i++)
    {
        res[pos] = set[i];
        comb_rec(set, res, i, pos + 1, n, k);
    }
}

void comb(const int* set, int n, int k)
{
    int* res = alloc_array(k);

    if (res)
        comb_rec(set, res, 0, 0, n, k);

    free(res);
}

int main(void)
{
    int set[5] = {1, 2, 3, 4, 5};
    comb(set, 5, 3);

    return 0;
}
