#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>
#include "queue.h"

char *read_line(FILE *f);

int save_queue(const char *filename, Queue *q, const char *mode);

int load_rows(const char *filename, Queue *original, Queue *sorted);

#endif