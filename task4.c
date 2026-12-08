#define _POSIX_C_SOURCE 200809L

#include <fcntl.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Использование: %s файл1 файл2\n", argv[0]);
        return 1;
    }

    FILE *src = fopen(argv[1], "r");
    if (src == NULL) {
        perror("Ошибка открытия исходного файла");
        return 1;
    }

    int result = 1;
    struct stat src_stat;
    if (fstat(fileno(src), &src_stat) == -1) {
        perror("Ошибка получения свойств исходного файла");
        goto close_src;
    }

    int dst_fd = open(argv[2], O_WRONLY | O_CREAT, 0666);
    if (dst_fd == -1) {
        perror("Ошибка открытия файла назначения");
        goto close_src;
    }

    FILE *dst = fdopen(dst_fd, "w");
    if (dst == NULL) {
        perror("Ошибка создания потока для файла назначения");
        close(dst_fd);
        goto close_src;
    }

    struct stat dst_stat;
    if (fstat(dst_fd, &dst_stat) == -1) {
        perror("Ошибка получения свойств файла назначения");
        goto close_dst;
    }
    if (src_stat.st_dev == dst_stat.st_dev && src_stat.st_ino == dst_stat.st_ino) {
        fputs("Укажи разные файлы\n", stderr);
        goto close_dst;
    }
    if (S_ISREG(dst_stat.st_mode) && ftruncate(dst_fd, 0) == -1) {
        perror("Ошибка очистки файла назначения");
        goto close_dst;
    }

    int c;
    while ((c = fgetc(src)) != EOF) {
        if (fputc(c, dst) == EOF) {
            perror("Ошибка записи");
            goto close_dst;
        }
    }

    if (ferror(src)) {
        perror("Ошибка чтения");
        goto close_dst;
    }
    if (fflush(dst) == EOF) {
        perror("Ошибка записи");
        goto close_dst;
    }
    if (fchmod(dst_fd, src_stat.st_mode & 0777) == -1) {
        perror("Ошибка fchmod");
        goto close_dst;
    }
    result = 0;

close_dst:
    if (fclose(dst) == EOF) {
        perror("Ошибка закрытия файла назначения");
        result = 1;
    }

close_src:
    if (fclose(src) == EOF) {
        perror("Ошибка закрытия исходного файла");
        result = 1;
    }
    return result;
}
