#include <stdlib.h>
#include <string.h>
#include "fileio.h"

#define MAX_LINE 1000000

char *read_line(FILE *f)
{
    char *buf = (char *)malloc(MAX_LINE);
    int len;

    if (buf == NULL)
        return NULL;

    if (fgets(buf, MAX_LINE, f) == NULL) {
        free(buf);
        return NULL;
    }

    len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        buf[--len] = '\0';
    return buf;
}

int save_queue(const char *filename, Queue *q, const char *mode)
{
    FILE *f = fopen(filename, mode);
    Node *cur;

    if (f == NULL)
        return 0;

    for (cur = q->head; cur != NULL; cur = cur->next) {
        fprintf(f, "%d", cur->value);
        if (cur->next != NULL)
            fprintf(f, " ");
    }
    fprintf(f, "\n");
    fclose(f);
    return 1;
}

int load_rows(const char *filename, Queue *original, Queue *sorted)
{
    FILE *f = fopen(filename, "r");
    char *line1, *line2;
    int ok;

    if (f == NULL)
        return 0;

    queue_init(original);
    queue_init(sorted);

    line1 = read_line(f);
    line2 = read_line(f);
    fclose(f);

    ok = line1 != NULL && line2 != NULL &&
         queue_from_string(original, line1) &&
         queue_from_string(sorted, line2);

    free(line1);
    free(line2);

    if (!ok) {
        queue_free(original);
        queue_free(sorted);
    }
    return ok;
}