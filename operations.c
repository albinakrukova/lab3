#include <stdlib.h>
#include "lab3.h"

Stack *stack_create(void) {
    Stack *s = malloc(sizeof(Stack));
    if (s == NULL) return NULL;
    s->head = NULL;
    return s;
}

void stack_push(Stack *s, int value) {
    if (s == NULL) return;
    Node *node = malloc(sizeof(Node));
    if (node == NULL) return;
    node->value = value;
    node->next = s->head;
    s->head = node;
}

int stack_pop(Stack *s, int *value) {
    if (s == NULL || s->head == NULL) return 0;
    Node *node = s->head;
    *value = node->value;
    s->head = node->next;
    free(node);
    return 1;
}

int stack_peek(Stack *s, int *value) {
    if (s == NULL || s->head == NULL) return 0;
    *value = s->head->value;
    return 1;
}

Stack *create_stack(int *numbers, int count) {
    Stack *s = stack_create();
    if (s == NULL) return NULL;
    for (int i = 0; i < count; i++) {
        stack_push(s, numbers[i]);
    }
    return s;
}

void free_stack(Stack *s) {
    if (s == NULL) return;
    int tmp;
    while (stack_pop(s, &tmp)) {}
    free(s);
}

static void move_all(Stack *from, Stack *to) {
    int value;
    while (stack_pop(from, &value)) {
        stack_push(to, value);
    }
}

Stack *insertion_sort(Stack *s) {
    Stack *sorted = stack_create();
    Stack *temporary = stack_create();
    if (sorted == NULL || temporary == NULL) {
        free_stack(sorted);
        free_stack(temporary);
        return NULL;
    }

    int value;
    while (stack_pop(s, &value)) {
        int top_val;
        while (stack_peek(sorted, &top_val) && top_val <= value) {
            stack_pop(sorted, &top_val);
            stack_push(temporary, top_val);
        }
        stack_push(sorted, value);
        move_all(temporary, sorted);
    }

    free_stack(temporary);
    free_stack(s);
    return sorted;
}

static Stack *merge_stacks(Stack *left, Stack *right) {
    Stack *reversed = stack_create();
    Stack *sorted = stack_create();
    if (reversed == NULL || sorted == NULL) {
        free_stack(reversed);
        free_stack(sorted);
        return NULL;
    }

    int lv, rv;
    while (stack_peek(left, &lv) && stack_peek(right, &rv)) {
        if (lv <= rv) {
            stack_pop(left, &lv);
            stack_push(reversed, lv);
        } else {
            stack_pop(right, &rv);
            stack_push(reversed, rv);
        }
    }

    move_all(left, reversed);
    move_all(right, reversed);
    move_all(reversed, sorted);

    free_stack(reversed);
    free_stack(left);
    free_stack(right);
    return sorted;
}

static Stack *sort_top(Stack *s, size_t count) {
    if (count == 0) return stack_create();
    if (count == 1) {
        Stack *one = stack_create();
        int value;
        if (stack_pop(s, &value)) {
            stack_push(one, value);
        }
        return one;
    }

    size_t left_count = count / 2;
    Stack *left = sort_top(s, left_count);
    Stack *right = sort_top(s, count - left_count);
    return merge_stacks(left, right);
}

Stack *merge_sort(Stack *s) {
    Stack *temporary = stack_create();
    if (temporary == NULL) return NULL;

    size_t count = 0;
    int value;
    while (stack_pop(s, &value)) {
        stack_push(temporary, value);
        count++;
    }
    move_all(temporary, s);
    free_stack(temporary);

    Stack *result = sort_top(s, count);
    free_stack(s);
    return result;
}