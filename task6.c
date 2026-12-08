#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <time.h>
#include <dirent.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>

int dirs = 0;
int files = 0;
int found = 0;

void print_info(const char *path, const char *name, const struct stat *st)
{
    char full[PATH_MAX];

    if (realpath(path, full) == NULL)
        strcpy(full, path);

    const char *creation_time = "недоступна";
#ifdef STATX_BTIME
    char date[64];
    struct statx info;
    const unsigned int mask = STATX_BTIME | STATX_INO;
    if (statx(AT_FDCWD, path, AT_SYMLINK_NOFOLLOW, mask, &info) == 0 &&
        (info.stx_mask & mask) == mask &&
        info.stx_ino == st->st_ino &&
        info.stx_dev_major == major(st->st_dev) &&
        info.stx_dev_minor == minor(st->st_dev)) {
        time_t seconds = (time_t)info.stx_btime.tv_sec;
        if (seconds == info.stx_btime.tv_sec) {
            struct tm *local = localtime(&seconds);
            if (local != NULL &&
                strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", local) != 0)
                creation_time = date;
        }
    }
#endif

    printf("Полный путь: %s\n", full);
    printf("Имя файла:   %s\n", name);
    printf("Размер:      %ld байт\n", (long)st->st_size);
    printf("Дата создания: %s\n", creation_time);
    printf("Права:       %04o\n", st->st_mode & 07777);
    printf("Inode:       %lu\n\n", (unsigned long)st->st_ino);
}

void search(const char *dir, const char *name)
{
    DIR *dp = opendir(dir);
    if (dp == NULL) {
        perror(dir);
        return;
    }
    dirs++;

    struct dirent *d;
    for (;;) {
        errno = 0;
        d = readdir(dp);
        if (d == NULL)
            break;

        if (strcmp(d->d_name, ".") == 0 || strcmp(d->d_name, "..") == 0)
            continue;

        char path[PATH_MAX];
        snprintf(path, sizeof(path), "%s/%s", dir, d->d_name);

        struct stat st;
        if (lstat(path, &st) == -1) {
            perror(path);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            search(path, name);
        } else {
            files++;
            if (strcmp(d->d_name, name) == 0) {
                found++;
                print_info(path, d->d_name, &st);
            }
        }
    }
    if (errno != 0)
        perror("Ошибка чтения каталога");

    if (closedir(dp) == -1)
        perror("Ошибка закрытия каталога");
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Использование: %s каталог имя_файла\n", argv[0]);
        return 1;
    }

    search(argv[1], argv[2]);

    if (found == 0)
        printf("Файл \"%s\" не найден\n", argv[2]);

    printf("Просмотрено каталогов: %d\n", dirs);
    printf("Просмотрено файлов: %d\n", files);
    return 0;
}
