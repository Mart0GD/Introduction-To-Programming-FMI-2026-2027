#include <stdio.h>
#include <stdlib.h>

/*
    ВАЖНО!!!
    Не трябва да освобождаваме масив след като сме реалокирали

    Имаме 4 възможни случая:

    1) Новият размер на заделяне е по-малък от предишния:

    > Адресът се пази и функцията просто изхвърля данните след новия размер

    2) Новият размер на заделяне е по-голям от предишния:

    > Старите данни се копират на нов адрес, като новите елементи се запълват с произволни невалидни стойности.
      Предишните данни се освобождават автоматично...

    3) Ако имаме размер 0:

    > Всички данни се изтриват (специфично е спрямо имплементации)

    4) Указателят е NULL, товага realloc играе ролята на malloc:
    
    > int *arr = realloc(NULL, sizeof(int) * 10); --> заделяме масив с 10 елемента 
*/

int main(void)
{
    int length1 = 4;
    int length2 = 10;

    int *ptr = (int*)malloc(sizeof(int) * length1);
    if(ptr == NULL)
    {
        printf("The object could not be allocated!\n");
        return 1;
    }  
    *ptr = 0;

    printf("value (not address) of ptr1 before realloc(): %p\n", (void *)ptr);

    int *temp = NULL;
    temp = (int*)realloc(ptr,length2 * sizeof(int));

    if(temp == NULL)
    {
        printf("No new object allocated. Old object remains!\n");
        free(ptr);
        return 1;
    }
    ptr = temp;

    printf("value (not address) of ptr1 after realloc(): %p\n", (void *)ptr);

    free(ptr);
    return 0;
}
