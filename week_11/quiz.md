## Какво ще изведе?

### 1.

```c
char s[] = "hello";
printf("%zu %zu\n", sizeof(s), strlen(s));
```

<details>
<summary>Отговор</summary>

**`6 5`**

`sizeof` брои целия масив, включително `'\0'`. `strlen` брои символите до `'\0'`, без него.

</details>

---

### 2.

```c
char c = '7';
int x = c - '0';
printf("%d %d\n", c, x);
```

<details>
<summary>Отговор</summary>

**`55 7`**

ASCII кодът на `'7'` е 55. Изваждането на `'0'` (48) превръща символа-цифра в истинското число.

</details>

---

### 3.

```c
char a[] = "abc";
char b[] = "abc";

if (a == b)
    printf("equal\n");
else
    printf("different\n");
```

<details>
<summary>Отговор</summary>

**`different`**

`==` сравнява **адресите** на двата масива, не съдържанието им. Правилно е `strcmp(a, b) == 0`.

</details>

---

### 4.

```c
if (strcmp("abc", "abc"))
    printf("equal\n");
else
    printf("different\n");
```

<details>
<summary>Отговор</summary>

**`different`** 😈

`strcmp` връща **`0`**, когато низовете са равни, а `0` е „лъжа“. Правилната проверка е `if (strcmp(a, b) == 0)`.

</details>

---

### 5.

```c
void f(char s[]) {
    printf("%zu\n", sizeof(s));
}

int main(void) {
    char a[100] = "hi";
    f(a);
    return 0;
}
```

<details>
<summary>Отговор</summary>

**`8`**

Масив, подаден на функция, се превръща в указател. `char s[]` в параметрите е същото като `char *s`, затова `sizeof` дава размера на указателя.

</details>

---

### 6.

```c
char buf[100];
fgets(buf, sizeof(buf), stdin);   /* въвеждаме: hi и Enter */
printf("%zu\n", strlen(buf));
```

<details>
<summary>Отговор</summary>

**`3`**

`fgets` запазва символа за нов ред, така че `buf` е `"hi\n"`.

</details>

---

### 7.

```c
char s[] = "hello";
char *p = s;
p++;
*p = 'a';
printf("%s %s\n", s, p);
```

<details>
<summary>Отговор</summary>

**`hallo allo`**

`p` сочи към `s[1]`, така че промяната засяга самия `s`. А `p` като низ започва от втория символ.

</details>

---

## Компилира ли се? Има ли бъг?

### 8.

```c
char s[] = "abc";
s = "xyz";
```

<details>
<summary>Отговор</summary>

**Грешка при компилация.**

На масив не може да се присвоява. Правилно е `strcpy(s, "xyz");`.

</details>

---

### 9.

```c
char *p = "abc";
p[0] = 'x';
printf("%s\n", p);
```

<details>
<summary>Отговор</summary>

**Компилира се, но е недефинирано поведение** — най-често `Segmentation fault`.

Низовите литерали обикновено са в памет само за четене. Ако искаш да го променяш, използвай `char p[] = "abc";`.

</details>

---

### 10.

```c
char s[] = {'h', 'i'};
printf("%s\n", s);
```

<details>
<summary>Отговор</summary>

**Недефинирано поведение.**

Инициализацията със скоби **не** добавя `'\0'`. Това е масив от символи, но не и низ. Трябва `{'h', 'i', '\0'}` или просто `"hi"`.

</details>

---

### 11.

```c
char s[3];
strcpy(s, "abc");
printf("%s\n", s);
```

<details>
<summary>Отговор</summary>

**Препълване на буфера** — недефинирано поведение.

`"abc"` заема **4** байта заради `'\0'`, а масивът е 3.

</details>

---

### 12.

```c
char *f(void) {
    char s[] = "hi";
    return s;
}

int main(void) {
    printf("%s\n", f());
    return 0;
}
```

<details>
<summary>Отговор</summary>

**Недефинирано поведение.**

`s` е локален масив, който изчезва при излизане от функцията, така че се връща висящ указател. Ако ти трябва низ от функция, използвай `malloc` или `static`.

</details>
