#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int sizes[] = {1000, 2000, 5000, 10000, 15000, 20000, 30000, 40000};
    int i, j;
    char name[64];
    FILE *f;

    srand((unsigned)time(NULL));

    for (i = 0; i < 8; i++) {
        sprintf(name, "tests/test_%d.txt", sizes[i]);
        f = fopen(name, "w");
        for (j = 0; j < sizes[i]; j++){
            fprintf(f, "%d ", rand() % 100000 - 50000);
        }
        fprintf(f, "\n");
        fclose(f);
        printf("Создан %s\n", name);
    }
    return 0;
}