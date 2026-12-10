#include "common.h"

int is_subseq(int *arr_a, int *arr_b, int size_a, int size_b)
{
    int i = 0;
    for(int index = 0; index < size_a && i < size_b; ++index)
    {
        if(arr_a[index] == arr_b[i])
        {
            ++i;
        }
    }

    return i == size_b;
}

int main(void)
{
    printf("Insert size1 and size2: ");
    
    int size1,size2;
    if(scanf("%d %d", &size1, &size2) != 2 || size2 > size1)
    {
        puts("Invalid data!");
        return 1;
    }

    int *arr1 = (int*)malloc(sizeof(int) * size1);
    if(!arr1) return 1;
    
    int *arr2 = (int*)malloc(sizeof(int) * size2);
    if(!arr2)
    {
        free(arr1);
        return 1;
    }

    read_array(arr1,size1);
    read_array(arr2,size2);

    int subseq = is_subseq(arr1, arr2, size1, size2);

    subseq && puts("Matching");
    !subseq && puts("Not matching");

    free(arr1);
    free(arr2);
    return 0;
}
