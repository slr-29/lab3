#include "stack.h"
#include <stdlib.h>

int stack_push(Stack *s, int val)
{
    if (s == NULL) {
        return 0;
    }

    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return 0;
    }

    node->data = val;
    node->next = s->top;
    s->top = node;
    return 1;
}

int stack_pop(Stack *s, int *out)
{
    if (s == NULL || s->top == NULL) {
        return 0;
    }

    Node *node = s->top;
    if (out != NULL) {
        *out = node->data;
    }

    s->top = node->next;
    free(node);
    return 1;
}