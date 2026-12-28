#include <stdlib.h>
#include "sort.h"

void selection_sort(Queue *q)
{
    Node *i, *j, *min;
    int tmp;

    for (i = q->head; i != NULL; i = i->next) {
        min = i;
        for (j = i->next; j != NULL; j = j->next) {
            if (j->value < min->value)
                min = j;
        }
        if (min != i) {
            tmp = i->value;
            i->value = min->value;
            min->value = tmp;
        }
    }
}

void quick_sort(int *arr, int left, int right)
{
    int i, j, pivot, tmp;

    if (left >= right)
        return;

    i = left;
    j = right;
    pivot = arr[left + (right - left) / 2];
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j)
        quick_sort(arr, left, j);
    if (i < right)
        quick_sort(arr, i, right);
}