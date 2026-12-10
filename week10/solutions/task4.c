#include "common.h"
#include <stdlib.h>

void sort(int *arr, int size);
void remove_neighbours_matching(int *arr, int *xsize);

int main(void)
{
    int size;
    if(scanf("%d", &size) != 1)
    {
        puts("Invalid data!");
        return 1;
    }

    int *arr = malloc(sizeof(int) * size);
    if(arr == NULL)
    {
        puts("Invalid data!");
        return 1;
    }

    read_array(arr,size);
    sort(arr, size);
    remove_neighbours_matching(arr, &size);

    for(int i = 0; i < size; ++i)
    {
        printf("%d ", arr[i]);
    }
    
    return 0;
}

void sort(int *arr, int size)
{
    // Insertion sort
    for(int i = 1; i < size; ++i)
    {
        int elem = arr[i];
        int pos = i;
        while(pos > 0 && elem < arr[pos - 1])
        {
            arr[pos] = arr[pos - 1];
            pos--;
        }
        arr[pos] = elem;
    }
}

void remove_neighbours_matching(int *arr, int* size) {

    int index = 0, removed = 0;
    for(int i = 0; i < *size; ++i, ++index)
    {
        int elem = arr[i];
        while(elem == arr[i + 1])
        {
            ++i;
            ++removed;
        }

        arr[index] = elem;
    }

    *size -= removed;
}
