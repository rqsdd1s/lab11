// lab11.1c.cpp
// Мигович Вячеслав Вадимович, група РІ-11
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі.
// Опрацювання файлів у стилі мови С (FILE*, fopen, fgetc, fclose).
// Варіант 18.
// Дано текстовий файл t. Відомо, що в цьому файлі є по крайній мірі чотири крапки.
// Знайти числа i (номер рядка у файлі) та j (номер позиції у рядку) – такі,
// що s[i][j] – четверта від кінця файлу крапка.
// Рядки та позиції у рядку нумеруються з 1.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void PrintTXT(const char* fname)          // виведення файлу на екран
{
    FILE* t = fopen(fname, "r");          // відкрили файл для зчитування
    if (t == NULL)
        return;

    int c;                                // прочитаний символ
    while ((c = fgetc(t)) != EOF)         // поки можна прочитати символ
        putchar(c);                       // виводимо його на екран
    printf("\n");

    fclose(t);
}

int CountDots(const char* fname)          // обчислення кількості крапок у файлі
{                                         // (-1, якщо файл не вдалося відкрити)
    FILE* t = fopen(fname, "r");          // відкрили файл для зчитування
    if (t == NULL)
        return -1;

    int c;                                // прочитаний символ
    int n = 0;                            // кількість крапок
    while ((c = fgetc(t)) != EOF)         // поки можна прочитати символ
        if (c == '.')
            n++;

    fclose(t);
    return n;
}

// пошук k-ї від початку файлу крапки;
// i, j – вихідні параметри: номер рядка та номер позиції у рядку;
// повертає 1, якщо крапку знайдено, і 0 – якщо ні
int FindDotByNumber(const char* fname, int k, int* i, int* j)
{
    FILE* t = fopen(fname, "r");          // відкрили файл для зчитування
    if (t == NULL)
        return 0;

    int c;                                // прочитаний символ
    int line = 1;                         // номер поточного рядка
    int pos = 0;                          // номер поточної позиції у рядку
    int n = 0;                            // кількість уже знайдених крапок

    while ((c = fgetc(t)) != EOF)         // поки можна прочитати символ
    {
        if (c == '\n')                    // перейшли на новий рядок
        {
            line++;
            pos = 0;
            continue;
        }
        pos++;
        if (c == '.')
        {
            n++;
            if (n == k)                   // це і є k-та крапка
            {
                *i = line;
                *j = pos;
                fclose(t);
                return 1;
            }
        }
    }

    fclose(t);
    return 0;                             // k-ї крапки у файлі немає
}

// пошук четвертої від кінця файлу крапки:
// якщо у файлі n крапок, то 4-та від кінця – це (n-3)-тя від початку
int FindFourthDotFromEnd(const char* fname, int* i, int* j)
{
    int n = CountDots(fname);             // загальна кількість крапок
    if (n < 4)                            // файл не відкрився або крапок замало
        return 0;
    return FindDotByNumber(fname, n - 3, i, j);
}

int main()
{
    char fname[100];                      // ім'я файлу
    int i, j;                             // номер рядка та позиції шуканої крапки

    printf("enter file name: ");
    scanf("%99s", fname);
    printf("\n");

    PrintTXT(fname);

    if (FindFourthDotFromEnd(fname, &i, &j))
        printf("4-th dot from the end: i = %d (line), j = %d (position)\n", i, j);
    else
        printf("file can not be opened or contains less than 4 dots\n");

    return 0;
}
