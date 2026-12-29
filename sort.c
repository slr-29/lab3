#include "sort.h"
#include <stddef.h>

void merge_stack(Stack *dst, Stack *left, Stack *right) {
    Stack temp = {NULL};
    int left_val = 0;
    int right_val = 0;
    int has_left = stack_pop(left, &left_val);
    int has_right = stack_pop(right, &right_val);

    while (has_left && has_right) {
        if (left_val <= right_val) {
            stack_push(&temp, left_val);
            has_left = stack_pop(left, &left_val);
        } else {
            stack_push(&temp, right_val);
            has_right = stack_pop(right, &right_val);
        }
    }

    while (has_left) {
        stack_push(&temp, left_val);
        has_left = stack_pop(left, &left_val);
    }

    while (has_right) {
        stack_push(&temp, right_val);
        has_right = stack_pop(right, &right_val);
    }

    int val = 0;
    while (stack_pop(&temp, &val)) {
        stack_push(dst, val);
    }
}

void merge_sort(Stack *s) {
    if (s == NULL) {
        return;
    }

    int first = 0;
    int second = 0;
    if (!stack_pop(s, &first)) {
        return;
    }
    if (!stack_pop(s, &second)) {
        stack_push(s, first);
        return;
    }

    Stack left = {NULL};
    Stack right = {NULL};
    stack_push(&left, first);
    stack_push(&right, second);

    int val = 0;
    int to_left = 1;
    while (stack_pop(s, &val)) {
        if (to_left) {
            stack_push(&left, val);
        } else {
            stack_push(&right, val);
        }
        to_left = !to_left;
    }

    merge_sort(&left);
    merge_sort(&right);
    merge_stack(s, &left, &right);
}

void insertion_sort(Stack *s) {
    if (s == NULL) {
        return;
    }

    Stack sorted = {NULL};
    int current = 0;
    int top_val = 0;

    while (stack_pop(s, &current)) {
        while (stack_pop(&sorted, &top_val)) {
            if (top_val > current) {
                stack_push(s, top_val);
            } else {
                stack_push(&sorted, top_val);
                break;
            }
        }
        stack_push(&sorted, current);
    }

    while (stack_pop(&sorted, &top_val)) {
        stack_push(s, top_val);
    }
}