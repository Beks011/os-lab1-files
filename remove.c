/*
 * Лабораторная работа 1 (средний вариант). Рекурсивное удаление каталога.
 * Используются только функции из раздела 1.2: scandir, unlink, rmdir.
 *
 * Идея: для каждого элемента сначала пробуем unlink().
 *  - обычный файл, жёсткая или символьная ссылка удаляются сразу
 *    (символьная ссылка на каталог удаляется как ссылка, внутрь не заходим);
 *  - если это каталог, unlink вернёт ошибку (EISDIR/EPERM),
 *    тогда рекурсивно чистим его и удаляем через rmdir().
 *
 * Сборка:  gcc remove.c -o remove
 * Запуск:  ./remove a
 */
#include <dirent.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

static int remove_dir(const char *path);

/* Удалить файл/ссылку или каталог по пути path */
static int remove_entry(const char *path)
{
    if (unlink(path) == 0) {
        printf("удалён файл:   %s\n", path);
        return 0;
    }
    if (errno == EISDIR || errno == EPERM)   /* это каталог */
        return remove_dir(path);

    fprintf(stderr, "unlink '%s': %s\n", path, strerror(errno));
    return -1;
}

/* Удалить содержимое каталога, затем сам каталог */
static int remove_dir(const char *path)
{
    struct dirent **list;
    int n = scandir(path, &list, NULL, alphasort);
    if (n == -1) {
        fprintf(stderr, "scandir '%s': %s\n", path, strerror(errno));
        return -1;
    }

    int result = 0;
    for (int i = 0; i < n; i++) {
        const char *name = list[i]->d_name;
        if (strcmp(name, ".") != 0 && strcmp(name, "..") != 0) {
            char child[4096];
            snprintf(child, sizeof(child), "%s/%s", path, name);
            if (remove_entry(child) == -1)
                result = -1;
        }
        free(list[i]);
    }
    free(list);

    if (rmdir(path) == -1) {
        fprintf(stderr, "rmdir '%s': %s\n", path, strerror(errno));
        return -1;
    }
    printf("удалён каталог: %s\n", path);
    return result;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <каталог>\n", argv[0]);
        return 1;
    }
    return remove_entry(argv[1]) == 0 ? 0 : 1;
}
