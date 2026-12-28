#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"

#define QUICK_REPEAT 100

int main(void)
{
    int sizes[] = {1000, 2000, 5000, 10000, 15000, 20000, 30000, 40000};
    int i, k;
    char name[64];
    char *line;
    FILE *f, *out;
    Queue q, copy;
    int *arr;
    clock_t start;
    double t_select, t_quick;

    out = fopen("results.csv", "w");
    if (out == NULL) {
        printf("Не удалось создать results.csv\n");
        return 1;
    }
    fprintf(out, "n,selection,quick\n");
    printf("%8s %15s %15s\n", "N", "выбор, с", "быстрая, с");

    for (i = 0; i < 8; i++) {
        sprintf(name, "tests/test_%d.txt", sizes[i]);
        f = fopen(name, "r");
        if (f == NULL) {
            printf("Нет файла %s, сначала make tests\n", name);
            continue;
        }
        line = read_line(f);
        fclose(f);
        if (line == NULL || !queue_from_string(&q, line)) {
            printf("Файл %s испорчен\n", name);
            free(line);
            continue;
        }
        free(line);

        queue_copy(&copy, &q); // прямой выбор
        start = clock();
        selection_sort(&copy);
        t_select = (double)(clock() - start) / CLOCKS_PER_SEC;
        queue_free(&copy);

        t_quick = 0; // быстрая
        for (k = 0; k < QUICK_REPEAT; k++) {
            arr = queue_to_array(&q);
            start = clock();
            quick_sort(arr, 0, q.size - 1);
            t_quick += (double)(clock() - start) / CLOCKS_PER_SEC;
            free(arr);
        }
        t_quick /= QUICK_REPEAT;

        printf("%8d %15.6f %15.6f\n", q.size, t_select, t_quick);
        fprintf(out, "%d,%f,%f\n", q.size, t_select, t_quick);
        queue_free(&q);
    }

    fclose(out);
    printf("Результаты записаны в results.csv\n");
    return 0;
}