#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Использование: %s файл1 файл2\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) == -1) {
        perror("Ошибка stat");
        return 1;
    }

    FILE *src = fopen(argv[1], "r");
    if (src == NULL) {
        perror("Ошибка открытия исходного файла");
        return 1;
    }

    FILE *dst = fopen(argv[2], "w");
    if (dst == NULL) {
        perror("Ошибка открытия файла назначения");
        fclose(src);
        return 1;
    }

    int c;
    while ((c = fgetc(src)) != EOF) {
        if (fputc(c, dst) == EOF) {
            perror("Ошибка записи");
            fclose(src);
            fclose(dst);
            return 1;
        }
    }

    if (ferror(src)) {
        perror("Ошибка чтения");
        fclose(src);
        fclose(dst);
        return 1;
    }

    if (fclose(src) == EOF) {
        perror("Ошибка закрытия исходного файла");
        return 1;
    }
    if (fclose(dst) == EOF) {
        perror("Ошибка закрытия файла назначения");
        return 1;
    }

    if (chmod(argv[2], st.st_mode & 0777) == -1) {
        perror("Ошибка chmod");
        return 1;
    }
    return 0;
}
