#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define SIZE 128

typedef char _bool;

#define true  1
#define false 0


/*  Задача 1
*   ---
*   Напишете функция, която приема два аргумента и разменя тяхната стойност.
*/

/*
*    Задача 2
*    ---
*    Напишете програма, която прочита от конзолата число n (n <= 128)
*    и след това прочита и n на брой елементи.
*
*    Съберете всички съседни елементи от ляво надясно
*    (последният елемент запазва стойността си) и принтирайте резултата!
*/

/*
*    Задача 3
*    ---
*    Напишете функция removePrime, която премахва всяко просто число
*    от масив с положителни елемнти.
*/

/*
*    Задача 4
*    ---
*    Напишете програма, която да принтира на конзолата
*    всички прости числа от 1 до 128.
*/

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void read_array(int arr[], int size)
{   
    for(int i = 0; i < size; ++i)
    {
        int res = scanf("%d", &arr[i]);
        if(res != 1)
        {
            puts("Invalid input!");
            exit(1);
        }
    }
}

void print_array(const int arr[], int size)
{
    for(int i = 0; i < size; ++i)
    {
        printf("%d ", arr[i]);
    }
}    

_bool is_prime(int number)
{
    if(number <= 1) return false;
    
    int border = number / 2;
    for(int i = 2; i <= border; ++i)
    {
        if(number % i == 0) return false; 
    }

    return true;
}

int remove_el(int arr[], int index, int size)
{
    assert(index >= 0 && index < size);

    for(int i = index; i < size - 1; ++i)
    {
        arr[i] = arr[i + 1];
    }

    return size - 1;
}

int main(void)
{
    _bool numbers[129] = {0};
    numbers[0] = 1;
    numbers[1] = 1;
    
    for(int i = 2; i <= 128; ++i)
    {
        if(numbers[i] == true) continue;

        for(int j = 2*i; j <= 128; j+=i)
        {
            numbers[j] = 1;
        }
    }    
    
    for(int i = 0; i <= 128; ++i)
    {
        if(!numbers[i])
        {
            printf("%d ", i);
        }
    }
}


