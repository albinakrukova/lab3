#ifndef LAB3_H
#define LAB3_H

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct Stack {
    Node *head;
} Stack;

Stack *stack_create(void);
void stack_push(Stack *s, int value);
int stack_pop(Stack *s, int *value);
int stack_peek(Stack *s, int *value);

Stack *create_stack(int *numbers, int count);
void free_stack(Stack *s);

Stack *insertion_sort(Stack *s);
Stack *merge_sort(Stack *s);

int get_choice();
int input_numbers(int **numbers, int *count);

void print_numbers(int *a, int n);
void print_stack(Stack *s);
int save_numbers(char *filename, int *a, int n, Stack *sorted);
void show_file(char *filename);
int load_test(char *filename, int **numbers, int *count);
double measure_time(int *a, int n, int use_merge);
void benchmark();
void sort_input();
void run_program(int argc, char *argv[]);

#endif