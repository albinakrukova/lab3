#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lab3.h"

void print_numbers(int *a, int n) {
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

void print_stack(Stack *s) {
    Stack *copy = stack_create();
    if (copy == NULL) return;

    int value;
    while (stack_pop(s, &value)) {
        printf("%d ", value);
        stack_push(copy, value);
    }
    printf("\n");

    while (stack_pop(copy, &value)) {
        stack_push(s, value);
    }
    free_stack(copy);
}

int save_numbers(char *filename, int *a, int n, Stack *sorted) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;

    fprintf(file, "исходный ряд: ");
    for (int i = 0; i < n; i++) fprintf(file, "%d ", a[i]);

    fprintf(file, "\nотсортированный ряд: ");
    Stack *copy = stack_create();
    int value;
    while (stack_pop(sorted, &value)) {
        fprintf(file, "%d ", value);
        stack_push(copy, value);
    }
    while (stack_pop(copy, &value)) {
        stack_push(sorted, value);
    }
    free_stack(copy);

    fprintf(file, "\n");
    return fclose(file) == 0;
}

void show_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("не удалось открыть файл %s\n", filename);
        return;
    }
    int c;
    while ((c = fgetc(file)) != EOF) putchar(c);
    fclose(file);
}

int load_test(char *filename, int **numbers, int *count) {
    FILE *file = fopen(filename, "r");
    int *a = NULL;
    int n = 0;
    int capacity = 0;
    int value;

    if (file == NULL) return 0;

    while (fscanf(file, "%d", &value) == 1) {
        if (n == capacity) {
            int new_capacity = (capacity == 0) ? 100 : capacity * 2;
            int *temp = realloc(a, new_capacity * sizeof(int));
            if (temp == NULL) {
                free(a);
                fclose(file);
                return 0;
            }
            capacity = new_capacity;
            a = temp;
        }
        a[n++] = value;
    }

    if (!feof(file) || n == 0) {
        free(a);
        fclose(file);
        return 0;
    }

    fclose(file);
    *numbers = a;
    *count = n;
    return 1;
}

double measure_time(int *a, int n, int use_merge) {
    int repeats = 10;
    double total = 0;

    for (int i = 0; i < repeats; i++) {
        Stack *s = create_stack(a, n);
        if (s == NULL) return -1;

        clock_t start = clock();
        if (use_merge) {
            s = merge_sort(s);
        } else {
            s = insertion_sort(s);
        }
        clock_t finish = clock();

        total += (double)(finish - start) / CLOCKS_PER_SEC;
        free_stack(s);
    }

    return total * 1000 / repeats;
}

void benchmark() {
    int sizes[] = {100, 250, 500, 1000, 2000, 4000, 8000};
    int total = 7;
    printf("\nколичество   вставками (мс)   слиянием (мс)\n");

    for (int i = 0; i < total; i++) {
        char filename[100];
        int *a;
        int n;

        snprintf(filename, sizeof(filename), "tests/test_%d.txt", sizes[i]);
        if (!load_test(filename, &a, &n)) {
            printf("ошибка чтения %s\n", filename);
            return;
        }

        double t1 = measure_time(a, n, 0);
        double t2 = measure_time(a, n, 1);
        free(a);

        if (t1 < 0 || t2 < 0) {
            printf("не хватает памяти для теста.\n");
            return;
        }
        printf("%-12d %-17.6f %.6f\n", n, t1, t2);
    }
}

void sort_input() {
    int *numbers = NULL;
    int count = 0;

    if (!input_numbers(&numbers, &count)) return;

    Stack *stack = create_stack(numbers, count);
    if (stack == NULL) {
        printf("не удалось создать стек.\n");
        free(numbers);
        return;
    }

    printf("\nисходный ряд: ");
    print_numbers(numbers, count);

    printf("стек (с вершины): ");
    print_stack(stack);

    stack = insertion_sort(stack);
    printf("отсортированный ряд: ");
    print_stack(stack);

    if (save_numbers("numbers.txt", numbers, count, stack))
        printf("результат сохранён в numbers.txt\n");
    else
        printf("не удалось сохранить файл.\n");

    free_stack(stack);
    free(numbers);
}

void run_program(int argc, char *argv[]) {
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        show_file(argv[2]);
        return;
    }
    if (argc != 1) {
        printf("корректные команды: ./lab3 или ./lab3 --file numbers.txt\n");
        return;
    }

    while (1) {
        int choice;
        printf("\n1. ввести числа и отсортировать\n");
        printf("2. сравнить время двух сортировок\n");
        printf("3. выход\n");
        choice = get_choice();

        if (choice == 1) sort_input();
        else if (choice == 2) benchmark();
        else break;
    }
}