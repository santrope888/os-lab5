#include <stdio.h>

#define CTRL_F 6

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Использование: %s имя_файла\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "w");
    if (f == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }

    printf("Вводите текст. Выход: Ctrl-F, затем Enter\n");

    int c;
    while ((c = getc(stdin)) != EOF && c != CTRL_F) {
        if (putc(c, f) == EOF) {
            perror("Ошибка записи в файл");
            fclose(f);
            return 1;
        }
    }

    if (ferror(stdin)) {
        perror("Ошибка чтения");
        fclose(f);
        return 1;
    }

    if (fclose(f) == EOF) {
        perror("Ошибка закрытия файла");
        return 1;
    }
    return 0;
}
