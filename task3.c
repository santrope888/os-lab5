#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Использование: %s имя_файла N\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[2]);
    if (n < 0) {
        fprintf(stderr, "N должно быть >= 0\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }

    int c;
    int lines = 0;
    while ((c = fgetc(f)) != EOF) {
        if (putc(c, stdout) == EOF) {
            perror("Ошибка записи");
            fclose(f);
            return 1;
        }
        if (c == '\n' && n > 0) {
            lines++;
            if (lines == n) {
                lines = 0;
                printf("--- нажмите Enter для продолжения ---");
                getc(stdin);
            }
        }
    }

    if (ferror(f)) {
        perror("Ошибка чтения файла");
        fclose(f);
        return 1;
    }

    if (fclose(f) == EOF) {
        perror("Ошибка закрытия файла");
        return 1;
    }
    return 0;
}
