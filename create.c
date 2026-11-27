/*
 * Лабораторная работа 1. Создание каталога с содержимым.
 * Используются только функции из раздела 1.2:
 * open, close, read, write, ftruncate, mkdir, link, symlink, chdir, getcwd.
 *
 * Сборка:  gcc create.c -o create
 * Запуск:  ./create
 * Проверка: ls -lR a   (или tree a)
 */
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* Завершение с сообщением об ошибке */
static void die(const char *what, const char *path)
{
    fprintf(stderr, "Ошибка: %s '%s': %s\n", what, path, strerror(errno));
    exit(1);
}

/* Записать в fd ровно n байт (write может записать меньше) */
static void write_all(int fd, const char *buf, size_t n, const char *path)
{
    while (n > 0) {
        ssize_t w = write(fd, buf, n);
        if (w == -1)
            die("write", path);
        buf += w;
        n -= (size_t)w;
    }
}

/* Создать новый файл и вернуть дескриптор */
static int create_file(const char *path)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_EXCL, S_IRWXU);
    if (fd == -1)
        die("open", path);
    return fd;
}

/* ---------- Функции для описания структуры ---------- */

/* Каталог */
static void make_dir(const char *path)
{
    if (mkdir(path, S_IRWXU) == -1)
        die("mkdir", path);
}

/* Пустой файл */
static void make_empty(const char *path)
{
    close(create_file(path));
}

/* Файл с заданной строкой (как echo: строка + перевод строки) */
static void make_text(const char *path, const char *text)
{
    int fd = create_file(path);
    write_all(fd, text, strlen(text), path);
    write_all(fd, "\n", 1, path);
    close(fd);
}

/* Файл из size нулевых байт */
static void make_zero(const char *path, off_t size)
{
    int fd = create_file(path);
    if (ftruncate(fd, size) == -1)
        die("ftruncate", path);
    close(fd);
}

/* Файл из size случайных байт (берём их из /dev/urandom) */
static void make_random(const char *path, size_t size)
{
    char buf[4096];
    int rnd = open("/dev/urandom", O_RDONLY);
    if (rnd == -1)
        die("open", "/dev/urandom");

    int fd = create_file(path);
    while (size > 0) {
        size_t chunk = size < sizeof(buf) ? size : sizeof(buf);
        ssize_t r = read(rnd, buf, chunk);
        if (r <= 0)
            die("read", "/dev/urandom");
        write_all(fd, buf, (size_t)r, path);
        size -= (size_t)r;
    }
    close(fd);
    close(rnd);
}

/* Символьная ссылка: target задаётся ОТНОСИТЕЛЬНО каталога, где лежит ссылка */
static void make_symlink(const char *target, const char *linkpath)
{
    if (symlink(target, linkpath) == -1)
        die("symlink", linkpath);
}

/* Жёсткая ссылка: oldpath должен уже существовать */
static void make_hardlink(const char *oldpath, const char *newpath)
{
    if (link(oldpath, newpath) == -1)
        die("link", newpath);
}

int main(void)
{
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) == NULL)
        die("getcwd", ".");
    printf("Рабочий каталог: %s\n", cwd);

    /* ===== ЗДЕСЬ МЕНЯТЬ ПОД ЗАДАНИЕ ПРЕПОДАВАТЕЛЯ =====
     * Порядок: сначала каталоги, потом файлы,
     * потом ссылки (жёсткая ссылка требует существующий файл). */

    /* каталоги */
    make_dir("a");
    make_dir("a/b");
    make_dir("a/c");
    make_dir("a/e");

    /* файлы */
    make_text("a/b/cat.txt", "catts");
    make_empty("a/c/dog.txt");
    make_random("a/e/g.bin", 500);
    make_zero("a/e/h.bin", 35);

    /* ссылки */
    make_symlink("c", "a/d");                    /* a/d -> c */
    make_hardlink("a/b/cat.txt", "a/e/f.txt");   /* a/e/f.txt = a/b/cat.txt */

    /* ===== КОНЕЦ ОПИСАНИЯ СТРУКТУРЫ ===== */

    printf("Каталог 'a' создан. Проверка: ls -lR a\n");
    return 0;
}
