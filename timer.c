#include "timer.h"
#include <windows.h>

void timer_start(Timer *t) {
    QueryPerformanceCounter(&t->start);
}

double timer_stop(Timer *t) {
    LARGE_INTEGER end, freq;
    QueryPerformanceCounter(&end);
    QueryPerformanceFrequency(&freq);
    return (double)(end.QuadPart - t->start.QuadPart) / (double)freq.QuadPart;
}