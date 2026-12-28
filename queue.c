#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include "queue.h"

void queue_init(Queue *q)
{
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

int queue_push(Queue *q, int value)
{
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL)
        return 0;
    n->value = value;
    n->next = NULL;

    if (q->tail == NULL) {
        q->head = n;
        q->tail = n;
    } else {
        q->tail->next = n;
        q->tail = n;
    }
    q->size++;
    return 1;
}

int queue_pop(Queue *q, int *value)
{
    Node *tmp;
    if (q->head == NULL)
        return 0;

    tmp = q->head;
    *value = tmp->value;
    q->head = tmp->next;
    if (q->head == NULL)
        q->tail = NULL;
    free(tmp);
    q->size--;

    return 1;
}

int queue_is_empty(Queue *q)
{
    return q->head == NULL;
}

void queue_free(Queue *q)
{
    int tmp;
    while (queue_pop(q, &tmp));
}

int queue_copy(Queue *dst, Queue *src)
{
    Node *cur;
    queue_init(dst);
    for (cur = src->head; cur != NULL; cur = cur->next) {
        if (!queue_push(dst, cur->value)) {
            queue_free(dst);
            return 0;
        }
    }
    return 1;
}

int queue_from_string(Queue *q, const char *str)
{
    const char *p = str;
    char *end;
    long num;

    queue_init(q);

    while (*p != '\0') {
        while (isspace((unsigned char)*p))
            p++;
        if (*p == '\0')
            break;

        num = strtol(p, &end, 10);

        if (end == p || num > INT_MAX || num < INT_MIN ||
            (*end != '\0' && !isspace((unsigned char)*end))) {
            queue_free(q);

            return 0;
        }

        if (!queue_push(q, (int)num)) {
            queue_free(q);
            
            return 0;
        }
        p = end;
    }
    return 1;
}

int *queue_to_array(Queue *q)
{
    int *arr;
    int i = 0;
    Node *cur;

    if (q->size == 0)
        return NULL;
    arr = (int *)malloc(q->size * sizeof(int));
    if (arr == NULL)
        return NULL;

    for (cur = q->head; cur != NULL; cur = cur->next)
        arr[i++] = cur->value;
    return arr;
}