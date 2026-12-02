// lab11.1cpp.cpp
// Мигович Вячеслав Вадимович, група РІ-11
// Лабораторна робота № 11.1. Пошук символів у текстовому файлі.
// Опрацювання файлів у стилі мови С++ (файлові потоки ifstream).
// Варіант 18.
// Дано текстовий файл t. Відомо, що в цьому файлі є по крайній мірі чотири крапки.
// Знайти числа i (номер рядка у файлі) та j (номер позиції у рядку) – такі,
// що s[i][j] – четверта від кінця файлу крапка.
// Рядки та позиції у рядку нумеруються з 1.

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void PrintTXT(char* fname)                // виведення файлу на екран
{
    ifstream fin(fname);                  // відкрили файл для зчитування
    string s;                             // прочитаний рядок
    while (getline(fin, s))               // поки можна прочитати рядок
    {
        cout << s << endl;                // виводимо його на екран
    }
    cout << endl;
}

int CountDots(char* fname)                // обчислення кількості крапок у файлі
{                                         // (-1, якщо файл не вдалося відкрити)
    ifstream fin(fname);                  // відкрили файл для зчитування
    if (!fin)
        return -1;

    string s;                             // прочитаний рядок
    int n = 0;                            // кількість крапок
    while (getline(fin, s))               // поки можна прочитати рядок
    {                                     // скануємо його і рахуємо крапки
        for (unsigned p = 0; p < s.length(); p++)
            if (s[p] == '.')
                n++;
    }
    return n;
}

// пошук k-ї від початку файлу крапки;
// i, j – параметри-посилання: номер рядка та номер позиції у рядку;
// повертає true, якщо крапку знайдено
bool FindDotByNumber(char* fname, int k, int& i, int& j)
{
    ifstream fin(fname);                  // відкрили файл для зчитування
    string s;                             // прочитаний рядок
    int line = 0;                         // номер поточного рядка
    int n = 0;                            // кількість уже знайдених крапок

    while (getline(fin, s))               // поки можна прочитати рядок
    {
        line++;
        for (unsigned p = 0; p < s.length(); p++)
            if (s[p] == '.')
            {
                n++;
                if (n == k)               // це і є k-та крапка
                {
                    i = line;
                    j = p + 1;            // позиції в рядку рахуємо з 1
                    return true;
                }
            }
    }
    return false;                         // k-ї крапки у файлі немає
}

// пошук четвертої від кінця файлу крапки:
// якщо у файлі n крапок, то 4-та від кінця – це (n-3)-тя від початку
bool FindFourthDotFromEnd(char* fname, int& i, int& j)
{
    int n = CountDots(fname);             // загальна кількість крапок
    if (n < 4)                            // файл не відкрився або крапок замало
        return false;
    return FindDotByNumber(fname, n - 3, i, j);
}

int main()
{
    char fname[100];                      // ім'я файлу
    int i, j;                             // номер рядка та позиції шуканої крапки

    cout << "enter file name: "; cin >> fname;
    cout << endl;

    PrintTXT(fname);

    if (FindFourthDotFromEnd(fname, i, j))
        cout << "4-th dot from the end: i = " << i
             << " (line), j = " << j << " (position)" << endl;
    else
        cout << "file can not be opened or contains less than 4 dots" << endl;

    return 0;
}
