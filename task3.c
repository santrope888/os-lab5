#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static int wait_for_key(void)
{
    if (fflush(stdout) == EOF ||
        fputs("Нажмите любую клавишу\n", stderr) == EOF)
        return -1;

    const int terminal = isatty(STDIN_FILENO);
    struct termios original;

    if (terminal) {
        if (tcgetattr(STDIN_FILENO, &original) == -1)
            return -1;

        struct termios input = original;
        input.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);
        input.c_iflag &= ~IXON;
        input.c_cc[VMIN] = 1;
        input.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &input) == -1)
            return -1;
    }

    int result = getc(stdin) == EOF && ferror(stdin) ? -1 : 0;
    int saved_errno = errno;
    if (terminal && tcsetattr(STDIN_FILENO, TCSAFLUSH, &original) == -1)
        return -1;
    errno = saved_errno;
    return result;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Использование: %s имя_файла N\n", argv[0]);
        return 1;
    }

    char *end;
    errno = 0;
    long n = strtol(argv[2], &end, 10);
    if (errno != 0 || end == argv[2] || *end != '\0' || n < 0) {
        fprintf(stderr, "N должно быть целым числом >= 0\n");
        return 1;
    }

    if (n > 0 && setvbuf(stdin, NULL, _IONBF, 0) != 0) {
        fputs("Ошибка настройки ввода\n", stderr);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        perror("Ошибка открытия файла");
        return 1;
    }

    int c;
    long lines = 0;
    while ((c = fgetc(f)) != EOF) {
        if (n > 0 && lines == n) {
            if (wait_for_key() == -1) {
                perror("Ошибка ожидания клавиши");
                fclose(f);
                return 1;
            }
            lines = 0;
        }
        if (putc(c, stdout) == EOF) {
            perror("Ошибка записи");
            fclose(f);
            return 1;
        }
        if (c == '\n' && n > 0)
            lines++;
    }

    if (ferror(f)) {
        perror("Ошибка чтения файла");
        fclose(f);
        return 1;
    }

    if (fflush(stdout) == EOF) {
        perror("Ошибка записи");
        fclose(f);
        return 1;
    }

    if (fclose(f) == EOF) {
        perror("Ошибка закрытия файла");
        return 1;
    }
    return 0;
}
