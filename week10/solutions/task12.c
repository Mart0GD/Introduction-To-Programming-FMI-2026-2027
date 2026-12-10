#include "common.h"

int gcd(int a, int b)
{   
    while(b != 0)
    {
        int tmp = a % b;
        a = b;
        b = tmp;
    }

    return a;
}

int main(void)
{
    printf("Insert n: ");
    int n;

    if(scanf("%d", &n) != 1)
    {
        puts("Invalid data!");
        return 1;
    }

    int *arr = (int*)malloc(sizeof(int) * n);
    if(!arr) return 1;

    read_array(arr, n);

    int *result = (int*)malloc(sizeof(int) * 2 * (n - 1));
    if(!result)
    {
        puts("Not enough memory!");
        free(arr);
        return 1;
    }

    int res_i = 0;
    for (int i = 0; i < n; ++i)
    {
        int curr = arr[i];

        // Естествени числа, не очакваме 0!
        int valid_prev = i > 0     && (curr % arr[i - 1] == 0 || arr[i - 1] % curr == 0);
        int valid_next = i < n - 1 && (curr % arr[i + 1] == 0 || arr[i + 1] % curr == 0);
    
        if (!valid_prev && !valid_next && i > 0)   // има предно число, между което да вмъкнем
        {
            result[res_i++] = gcd(curr, arr[i - 1]);
        }

        result[res_i++] = curr;
    }    


    for(int i = 0; i < res_i; ++i)
    {
        printf("%d ", result[i]);
    }
    
    free(arr);
    free(result);
    arr = NULL;
    result = NULL;
    
    return 0;
}
