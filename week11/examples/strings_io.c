#include <stdio.h>
#include <stdlib.h>

char* read_manually();

int main(){

    char c;
    char str[1024];

    /*
    *    Вариант 1 -> четене със scanf
    *
    *    Чете до бяло поле (\n, \t, \r и т.н)
    *    !!ВНИМАНИЕ!! Може да препълни буфера...
    */
    
    scanf("%s", str);

    /*
    *    Вариант 2 -> четене с fgets
    *
    *    Безопасният начин да четем от стандартния вход.
    *    Чете до \n или докато не изхрачи буфера! При срещане на \n остава в низа
    */
    
    char *res = fgets(str, sizeof(str), stdin);

    /*
    *    Отърваваме се новия ред накрая на низа!
    */
    
    if(res != NULL)
    {
        char* tmp = res;
        while(*tmp != '\0' && *tmp != '\n')
        {
            ++tmp;
        }
        
        *tmp = '\0';
    }
    

    // Четем ръчно
    char* text = read_manually();
    free(text); text = NULL;

    /*
        fgetc vs getc

        getc  --> макрос, не е безопасен във всеки случай.
        fgetc --> функция, може да е по-бавно но няма значение.
    */

    symb = fgetc(stdin);
    symb = getc(stdin);
}


char* read_manually(){
    const int step = 2;
    int buffer = 1024;

    char* text = (char*)malloc(buffer);
    if(!text) return text;

    int iter = 0, c;
    while ((c = fgetc(stdin)) != EOF && c != '\n')
    {
        // Нямаме памет! 
        if(iter + 1 >= buffer){
            char* temp = realloc(text, buffer * step * sizeof(char));
            if(!temp){
                free(text);
                return NULL;
            }
            text = temp;
            buffer *= step;
        }
        text[iter++] = c;
    }

    // Сложи терминираща нула
    text[iter] = '\0';
    
    return text;
}
