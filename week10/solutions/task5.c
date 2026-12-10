#include "common.h"
#include <stdlib.h>

void sort(int *arr, int size);

int main(void)
{
    int size1,size2,size3;
    if(scanf("%d %d %d", &size1, &size2, &size3) != 3)
    {
        puts("Invalid data!");
        return 0;
    }

    int *arr1 = (int*)malloc(size1 * sizeof(int));
    if(arr1 == NULL)
    {
        puts("No available memory!");
        return 0;
    }
    
    int *arr2 = (int*)malloc(size2 * sizeof(int));
    if(arr2 == NULL)
    {
        free(arr1);
        puts("No available memory!");
        return 0;
    }
    
    int *arr3 = (int*)malloc(size3 * sizeof(int));
    if(arr3 == NULL)
    {
        free(arr1);
        free(arr2);
        puts("No available memory!");
        return 0;
    }

    read_array(arr1, size1);
    read_array(arr2, size2);
    read_array(arr3, size3);
    
    sort(arr1,size1);
    sort(arr2,size3);
    sort(arr3,size3);

    int cnt = 0;
    for(int i = 0; i < size1; ++i)
    {
        char found = 0;
        for(int j = 0; j < size2; ++j)
        {
            if(arr1[i] == arr2[j])
            {
                for(int k = 0; k < size1; ++k)
                {
                    if(arr1[i] == arr3[k])
                    {
                        cnt++;
                    }
                }
            }
        }

    }

    printf("Matching pairs: %d\n", cnt);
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

