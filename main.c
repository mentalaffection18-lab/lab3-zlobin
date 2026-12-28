#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"
#include "sort.h"
#include "fileio.h"

#define RESULT_FILE "result.txt"

void print_queue(Queue *q)
{
    Node *cur;
    for (cur = q->head; cur != NULL; cur = cur->next)
        printf("%d ", cur->value);
    printf("\n");
}

int show_file(const char *filename)
{
    Queue original, sorted;

    if (!load_rows(filename, &original, &sorted)) {
        printf("Не удалось прочитать файл \"%s\"\n", filename);
        return 1;
    }

    printf("Предыдущий введенный ряд: ");
    print_queue(&original);
    printf("Отсортированный ряд:      ");
    print_queue(&sorted);

    queue_free(&original);
    queue_free(&sorted);
    return 0;
}

void run_once(void)
{
    Queue q;
    char *line;

    printf("Введите числа через пробел: ");
    line = read_line(stdin);
    if (line == NULL) {
        printf("\nВвод закончился\n");
        return;
    }

    if (!queue_from_string(&q, line)) {
        printf("Ошибка: нужно вводить только целые числа через пробел\n");
        free(line);
        return;
    }
    free(line);

    if (queue_is_empty(&q)) {
        printf("Ошибка: вы не ввели ни одного числа\n");
        return;
    }

    printf("Очередь:             ");
    print_queue(&q);

    if (!save_queue(RESULT_FILE, &q, "w")) {
        printf("Не удалось записать в файл %s\n", RESULT_FILE);
        queue_free(&q);
        return;
    }

    selection_sort(&q);
    printf("После сортировки:    ");
    print_queue(&q);

    if (!save_queue(RESULT_FILE, &q, "a")){
        printf("Не удалось записать в файл %s\n", RESULT_FILE);
    }
    else{
        printf("Ряды записаны в файл %s\n", RESULT_FILE);
    }

    queue_free(&q);
}

int main(int argc, char *argv[])
{
    char *answer;
    int again;

    if (argc > 1) {
        if (strcmp(argv[1], "--file") == 0 && argc == 3)
            return show_file(argv[2]);

        printf("Использование:\n");
        printf("  %s                 - ввести ряд и отсортировать\n", argv[0]);
        printf("  %s --file <файл>   - показать ряды из файла\n", argv[0]);
        return 1;
    }

    do {
        run_once();

        printf("Повторить? (y/n): ");
        answer = read_line(stdin);
        if (answer == NULL) {
            printf("\n");
            break;
        }
        again = (answer[0] == 'y' || answer[0] == 'Y');
        free(answer);
        printf("\n");
    } while (again);

    return 0;
}