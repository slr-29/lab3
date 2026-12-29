#ifndef SORT_H
#define SORT_H
#include "stack.h"

void merge_stack(Stack *dst, Stack *left, Stack *right);
void merge_sort(Stack *s);
void insertion_sort(Stack *s);

#endif