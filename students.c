#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static const struct Student {
    char name[100];
    int age;
    float iq_score;
} students[] = {
    {"Alice", 20, 130.5},
    {"Bob", 22, 120.0},
    {"Charlie", 19, 110.2},
    {"David", 21, 115.3},
    {"Eve", 20, 125.4},
    {"Frank", 23, 118.7},
    {"Grace", 22, 122.1},
    {"Hannah", 21, 119.5},
    {"Ivy", 22, 121.3},
    {"Jack", 23, 117.8},
    {"Karen", 21, 116.4},
    {"Leo", 22, 119.9},
    {"Mona", 20, 123.4},
    {"Nina", 21, 120.6},
    {"Oscar", 22, 118.9}
};

int who_cleans_the_floor(void)
{
    srand((unsigned int)time(NULL)); // Инициализация генератора случайных чисел текущим временем

    int number = rand() % (sizeof(students) / sizeof(students[0])); // Выбор случайного студента из массива
    struct Student selected_student = students[number];

    printf("Дежурить остается: %s\n", selected_student.name);
    printf("Возраст: %d\n", selected_student.age);
    printf("IQ: %.0f%%\n", selected_student.iq_score);

    return 0;
}

int main(int argc, char *argv[])
{
    // Проверка аргументов командной строки
    if (argc == 1)
        return who_cleans_the_floor();

    // Если переданы аргументы командной строки, можно обработать их здесь
    if (strcmp(argv[1], "help") == 0) {
        printf("Использование: %s [help] | name <имя>\n", argv[0]);
        return 0;
    }

    // Обработка аргумента "name" для поиска студента по имени
    if (strcmp(argv[1], "name") == 0) {
        if (argc < 3) {
            printf("Использование: %s name <имя>\n", argv[0]);
            return 1;
        }
        const char *name = argv[2];
        for (size_t i = 0; i < sizeof(students) / sizeof(students[0]); i++) {
            if (strcmp(students[i].name, name) == 0) {
                printf("Найден студент: %s\n", students[i].name);
                printf("Возраст: %d\n", students[i].age);
                printf("IQ: %.0f%%\n", students[i].iq_score);
                return 0;
            }
        }
        printf("Студент с именем %s не найден\n", name);
        return 1;
    }

    // Если передан неизвестный аргумент командной строки
    printf("Неизвестный аргумент: %s\n", argv[1]);
    printf("Использование: %s [help] | name <имя>\n", argv[0]);
    return 1;
}