#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define BUFFER 1024

size_t      my_strlen(const char *str);
char*       my_strcpy(char *where, const char *what);
int         is_prefix(const char *where, const char *what);
const char* my_strstr(const char *needle, const char *haystack);
const char* my_strchr(const char *str, char c);
int         my_strcmp(const char *str1, const char *str2);
int         my_atoi  (const char *str);

int main(){

    // Заделяне на read only memory (имаме автоматична \0)
    char my_string[] = "Here is some text";

    char my_other_string[] = {'t','h','i','s',' ','i','s',' ','a','n','o','t','h','e','r', '\0'}; // <-- терминираща нула

    // Алокираме 1024 байта памет
    char *dynamic_string = (char*)malloc(BUFFER);
    if(!dynamic_string) return 1;

    // !! НЕ ПРАВЕТЕ !!
    // dynamic_string = "ТОВА Е ТЕЧ НА ПАМЕТ"

    printf("Length: %d", my_strlen(my_string));

    printf("My number: %d", my_atoi("123jjsa2"));

    // Не забравяме да освободим паметта!
    free(dynamic_string);
    dynamic_string = NULL;
    return 0;
}


int is_prefix(const char* where, const char* what){
    if(!what || !where) return 0;

    while (*what && *where && *what == *where)
    {
        ++what;
        ++where;
    }
    
    return *what == '\0';
}

/*
*    Стандартно сравнение на низове (CASE SENSITIVE)
*/
int my_strcmp(const char* str1, const char* str2){
    assert(str1 && str2);

    while (*str1 && *str2 && *str1 == *str2) {
        ++str1; ++str2;
    }
    
    return *str1 - *str2;
}


/*
*    Копирането на низове по подразбиране не се очаква да заделя памет
*    затова копираме само 1:1
*/
char* my_strcpy(char *where, const char *what){
    if(what == NULL || where == NULL) return NULL;

    char* temp = where;
    while((*(temp++) = *(what++)))   ;

    return where;
}

/*
*    Това е операция, която минава през всеки символ,
*    ДА НЕ СЕ ИЗВИКВА В ЦИКЛИ --> for(int i = 0; i < strlen(str); ++i);
*/
size_t my_strlen(const char *str){
    if(str == NULL) return 0;

    size_t len = 0;
    while(*str++) ++len;

    return len;
}  

/*
*    Търсем префикс с отместване докато не достигнем до края на проверения низ     
*/
const char* my_strstr(const char *needle, const char *haystack){
    if(!needle || !haystack) return NULL;
    if(*needle == '\0') return haystack;

    const char* haystack_end = haystack + my_strlen(haystack);
    unsigned needle_len = my_strlen(needle);

    while (haystack + needle_len <= haystack_end)
    {
        if (is_prefix(haystack, needle))
            return haystack;

            ++haystack;
    }

    return NULL;
}

/*
*    Връща мястото на среща на първия такъв символ в низа
*    Ако няма е NULL
*/
const char* my_strchr(const char *str, char c)
{
    if(!str) return NULL;

    while(*str != '\0')
    {
        if(*str == c) return str;
        ++str;
    }

    return NULL;
}

/*
*    Превръща низа в число
*/
int my_atoi(const char *str)
{
    assert(str != NULL);

    int number = 0;
    while(*str != '\0' && *str >= '0' && *str <= '9')
    {    
        number = number * 10 + (*str - '0');
        ++str;
    }

    return number;
}
