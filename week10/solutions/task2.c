#include "common.h"

int main(void)
{
    int size1, size2;
    if(scanf("%d %d", &size1, &size2) != 2)
    {
        puts("Invalid data!");
        return 1;
    }

    int *arr1 = (int*)malloc(sizeof(int) * size1);
    if(arr1 == NULL) return 1;

    int *arr2 = (int*)malloc(sizeof(int) * size2);
    if(arr2 == NULL)
    {
        free(arr1);
        return 1;
    }

    read_array(arr1, size1);
    read_array(arr2, size2);
    
    int *sorted = (int*)malloc(sizeof(int) * (size1 + size2));
    if(sorted == NULL)
    {
        free(arr1);
        free(arr2);
    }

    int i1 = 0, i2 = 0, is = 0;
    while(i1 < size1 && i2 < size2)
    {

        if(arr1[i1] < arr2[i2])
        {
            sorted[is] = arr1[i1++];
        }
        else
        {
            sorted[is] = arr2[i2++];
        }
        
        is++;
    }

    while(i1 < size1) sorted[is++] = arr1[i1++];
    while(i2 < size2) sorted[is++] = arr2[i2++];
    
    for(int i = 0; i < is; ++i)
    {
        printf("%d ", sorted[i]);
    }
    
    free(arr1);
    free(arr2);
    free(sorted);
}
