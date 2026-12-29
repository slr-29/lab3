#ifndef TIMER_H
#define TIMER_H

#include <windows.h>

typedef struct Timer{
    LARGE_INTEGER start;
} Timer;

void timer_start(Timer *t);
double timer_stop(Timer *t);

#endif