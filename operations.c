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

Node *stack_pop(Stack *s) {
    if (s == NULL || s->head == NULL) return NULL;
    Node *node = s->head;
    s->head = node->next;
    node->next = NULL;
    return node;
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
    while (s->head != NULL) {
        free(stack_pop(s));
    }
    free(s);
}

static void move_all(Stack *from, Stack *to) {
    while (from->head != NULL) {
        Node *node = stack_pop(from);
        node->next = to->head;
        to->head = node;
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

    while (s->head != NULL) {
        Node *node = stack_pop(s);
        int top_val;

        while (sorted->head != NULL && stack_peek(sorted, &top_val) && top_val <= node->value) {
            Node *tmp = stack_pop(sorted);
            tmp->next = temporary->head;
            temporary->head = tmp;
        }

        node->next = sorted->head;
        sorted->head = node;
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

    while (left->head != NULL && right->head != NULL) {
        int lv, rv;
        stack_peek(left, &lv);
        stack_peek(right, &rv);

        if (lv <= rv) {
            Node *node = stack_pop(left);
            node->next = reversed->head;
            reversed->head = node;
        } else {
            Node *node = stack_pop(right);
            node->next = reversed->head;
            reversed->head = node;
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
        Node *node = stack_pop(s);
        if (node != NULL) {
            node->next = one->head;
            one->head = node;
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
    while (s->head != NULL) {
        Node *node = stack_pop(s);
        node->next = temporary->head;
        temporary->head = node;
        count++;
    }
    move_all(temporary, s);
    free_stack(temporary);

    Stack *result = sort_top(s, count);
    free_stack(s);
    return result;
}