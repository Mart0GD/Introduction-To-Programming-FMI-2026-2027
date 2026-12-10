#include "common.h"

int main(void)
{
    int size;
    if(scanf("%d", &size) != 1)
    {
        puts("Invalid data!");
        return 1;
    }

    int *arr = (int*)malloc(sizeof(int) * size);
    if(!arr) return 1;

    /*
    *    На всеки индекс имаме дължината на най-дългата последователна редица
    *    завършваща с това число
    */
    int *dyn = (int*)malloc(sizeof(int) * size);
    if(!dyn)
    {
        free(arr);
        return 1;
    }
    
    read_array(arr, size);

    int max = 0;
    for(int i = 0; i < size; ++i)
    {
        dyn[i] = 1;
        for(int j = 0; j < i; ++j)
        {
            /*
            *    Искаме числото ни да е по-голямо от разгледаното: 5 >= 2
            *    Искаме да е и най-дългата редица!
            *
            *    2 3 1 5
            *    2 -> 3 -> 5 (тази е по-дълга)
            *    1 -> 5
            */ 
            if(arr[j] <= arr[i] && dyn[j] + 1 > dyn[i])
            {
                dyn[i] = dyn[j] + 1;
            }
        }

        if(dyn[i] > max) max = dyn[i];
    }
    
    printf("Maximum length %d", max);
    
    free(arr);
    free(dyn);
    arr = NULL;
    dyn = NULL;

    return 0;
}
