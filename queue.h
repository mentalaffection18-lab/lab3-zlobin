#ifndef QUEUE_H
#define QUEUE_H


typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} Queue;

void queue_init(Queue *q); // нулевая очередь
int queue_push(Queue *q, int value); // добавить в конец
int queue_pop(Queue *q, int *value); // забрать с начала
int queue_is_empty(Queue *q); // проверяет пустоту
void queue_free(Queue *q); // очищает память
int queue_copy(Queue *dst, Queue *src); // копирует очередь

int queue_from_string(Queue *q, const char *str);
int *queue_to_array(Queue *q);

#endif