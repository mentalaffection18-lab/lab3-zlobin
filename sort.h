#ifndef SORT_H
#define SORT_H

#include "queue.h"

void selection_sort(Queue *q); // простая сортировка за O(n**2)

void quick_sort(int *arr, int left, int right); // быстрая сортировка за nlog(n)

#endif