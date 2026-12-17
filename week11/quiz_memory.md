### 1.

```c
int *p = malloc(10 * sizeof(int));
printf("%zu\n", sizeof(p));
free(p);
```

<details>
<summary>Отговор</summary>

`sizeof(p)` е размерът на **указателя**, не на заделената памет. Няма как да разбереш колко памет е заделена само от указателя, затова размера го пазиш в отделна променлива.

</details>

---

### 2.

```c
int n = 5;
int *arr = malloc(n);

for (int i = 0; i < n; i++)
    arr[i] = i;

free(arr);
```

<details>
<summary>Отговор</summary>

**Препълване на буфера** — недефинирано поведение, макар често да „изглежда, че работи“.

`malloc` приема **байтове**, не брой елементи. Заделени са 5 байта, а за 5 числа от тип `int` трябват 20. Правилно е `malloc(n * sizeof(int))`.

</details>

---

### 3.

```c
int *p = malloc(100 * sizeof(int));
p = malloc(200 * sizeof(int));
free(p);
```

<details>
<summary>Отговор</summary>

**Изтичане на памет (memory leak).**

Вторият `malloc` презаписва указателя и първият блок става недостижим. Той никога няма да бъде освободен.

</details>

---

### 4.

```c
int *p = malloc(sizeof(int));
*p = 42;
free(p);
printf("%d\n", *p);
```

<details>
<summary>Отговор</summary>

**Недефинирано поведение (use after free).**

След `free` указателят още съдържа стария адрес, но паметта вече не е твоя. Може да изведе `42`, „боклук“ или да се срине. Добра практика е след `free` да пишеш `p = NULL;`.

</details>

---

### 5. Кой от двата варианта е наред?

```c
/* Вариант А */
int *p = malloc(10 * sizeof(int));
free(p);
free(p);

/* Вариант Б */
int *q = malloc(10 * sizeof(int));
free(q);
q = NULL;
free(q);
```

<details>
<summary>Отговор</summary>

**Б е наред, А е бъг.**

В "A" имаме двойно освобождаване!
</details>

---

### 6.

```c
int arr[5] = {1, 2, 3, 4, 5};
int *p = arr;
free(p);
```

<details>
<summary>Отговор</summary>

**Недефинирано поведение.**

`free` се вика **само** за памет, върната от `malloc`, `calloc` или `realloc`. `arr` е локален масив в стека и се освобождава автоматично.

</details>