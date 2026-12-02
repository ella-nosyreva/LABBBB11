# Лабораторная работа №11: Структуры данных

## Условие задачи (Вариант 10)

Создать структуру для хранения записи «Компьютер».

**Поля записи:**
*   название;
*   частота;
*   объём оперативной памяти;
*   наличие DVD ROM;
*   стоимость.

Организовать ввод трех значений структур. Выполнить обработку 3 переменных структурного типа:
1.  Вывести все введенные записи.
2.  Определить количество компьютеров с объёмом оперативной памяти больше 10 Гбайт и напечатать все сведения о них.

---

## 1. Алгоритм

1.  Задать константы: количество записей `COUNT = 3` и пороговое значение памяти `MIN_RAM = 10`.
2.  Описать структуру `Computer` со всеми полями записи.
3.  Настроить локализацию для корректного отображения русскоязычных сообщений в консоли.
4.  В цикле от 0 до 2 запросить у пользователя и считать данные для 3 записей: название, частоту, объём ОЗУ, наличие DVD и стоимость.
5.  Вызвать функцию обработки `process_computers`:
    *   В цикле проверить каждую запись на условие `ram > MIN_RAM`.
    *   Если условие выполняется, вывести запись на экран и увеличить счётчик найденных `found`.
    *   Если ни одна запись не подошла (`found == 0`), вывести соответствующее сообщение.
    *   Вернуть итоговое количество найденных компьютеров.
6.  Вывести на экран общее количество подходящих компьютеров.
7.  Завершить выполнение программы.

## 2. Реализация программы

Исходный код программы (`main.c`):

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

#define COUNT 3
#define MIN_RAM 10

struct Computer {
    char name[50];
    double frequency;
    int ram;
    int has_dvd;
    double price;
};

void print_computer(struct Computer c);
int process_computers(struct Computer comps[], int count);

// Вспомогательная функция для безопасного ввода числа
double get_double() {
    char buf[50];
    scanf(" %49s", buf);
    // Заменяем запятую на точку, если пользователь ввел запятую
    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == ',') buf[i] = '.';
    }
    return atof(buf);
}

int main() {
    struct Computer computers[COUNT];
    int i, found_count;

    setlocale(LC_ALL, "RUS");

    printf("Программа учета компьютеров\n\n");

    for (i = 0; i < COUNT; i++) {
        printf("Ввод данных для записи %d:\n", i + 1);
        
        printf("Введите название: ");
        scanf(" %[^\n]", computers[i].name); 
        
        printf("Введите частоту (ГГц): ");
        computers[i].frequency = get_double();
        
        printf("Введите объём оперативной памяти (ГБ): ");
        scanf("%d", &computers[i].ram);
        
        printf("Наличие DVD ROM (1 - да, 0 - нет): ");
        scanf("%d", &computers[i].has_dvd);
        
        printf("Введите стоимость (руб): ");
        computers[i].price = get_double();
        
        while (getchar() != '\n'); 
        printf("\n");
    }

    found_count = process_computers(computers, COUNT);
    printf("\nВсего компьютеров с ОЗУ > %d ГБ: %d\n", MIN_RAM, found_count);

    return 0;
}

void print_computer(struct Computer c) {
    printf("  Название: %s\n", c.name);
    printf("  Частота: %.2lf ГГц\n", c.frequency);
    printf("  ОЗУ: %d ГБ\n", c.ram);
    printf("  DVD ROM: %s\n", c.has_dvd ? "Да" : "Нет");
    printf("  Стоимость: %.2lf руб\n", c.price);
}

int process_computers(struct Computer comps[], int count) {
    int i, found = 0;

    printf("--- Компьютеры с объёмом ОЗУ более %d ГБ ---\n", MIN_RAM);
    
    for (i = 0; i < count; i++) {
        if (comps[i].ram > MIN_RAM) {
            printf("\nЗапись %d:\n", i + 1);
            print_computer(comps[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("Компьютеров с ОЗУ более %d ГБ не найдено.\n", MIN_RAM);
    }

    return found;
}
