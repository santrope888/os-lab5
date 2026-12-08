#include <stdio.h>
#include <dirent.h>
#include <errno.h>

int print_dir(const char *path)
{
    DIR *dp = opendir(path);
    if (dp == NULL) {
        perror("Ошибка открытия каталога");
        return -1;
    }

    printf("Каталог: %s\n", path);

    struct dirent *d;
    errno = 0;
    while ((d = readdir(dp)) != NULL) {
        printf("  %s\n", d->d_name);
        errno = 0;
    }
    if (errno != 0) {
        perror("Ошибка чтения каталога");
        closedir(dp);
        return -1;
    }

    if (closedir(dp) == -1) {
        perror("Ошибка закрытия каталога");
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Использование: %s каталог\n", argv[0]);
        return 1;
    }

    int err = 0;
    if (print_dir(".") == -1)
        err = 1;
    printf("\n");
    if (print_dir(argv[1]) == -1)
        err = 1;
    return err;
}
