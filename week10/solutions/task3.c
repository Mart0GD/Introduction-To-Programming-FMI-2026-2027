#include "common.h"
#include <stdlib.h>

int main(void)
{
    int size;
    if(scanf("%d", &size) != 1)
    {
        puts("Error!");
        return 1;
    }

    int *arr = malloc(sizeof(int) * size);
    if(!arr) return 1;

    read_array(arr, size);

    int index = 0, removed = 0;
    for(int i = 0; i < size; ++i, ++index)
    {
        int elem = arr[i];
        while(elem == arr[i + 1])
        {
            ++i;
            ++removed;
        }

        arr[index] = elem;
    }

    size -= removed;

    for(int i = 0; i < size; ++i)
    {
        printf("%d ", arr[i]);
    }
    
    free(arr);
}
