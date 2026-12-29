#ifndef STACK_H
#define STACK_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

int stack_push(Stack *s, int value);
int stack_pop(Stack *s, int *out_value);

#endif