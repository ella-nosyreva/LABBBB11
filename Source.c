#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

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
        scanf("%lf", &computers[i].frequency);

        printf("Введите объём оперативной памяти (ГБ): ");
        scanf("%d", &computers[i].ram);

        printf("Наличие DVD ROM (1 - да, 0 - нет): ");
        scanf("%d", &computers[i].has_dvd);

        printf("Введите стоимость (руб): ");
        scanf("%lf", &computers[i].price);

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

//Acer Aspire 2,4 8 1 45000
//ASUS ROG 2,8 32 1 80000
//HP Pavilion 2,8 32 1 80000