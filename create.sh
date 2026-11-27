#!/bin/sh
# Лабораторная работа 1. Создание того же каталога командами оболочки.
# Запуск: chmod u+x create.sh && ./create.sh
# Проверка: ls -lR a   (или tree a)

set -e            # остановиться при первой ошибке

mkdir a
cd a
mkdir b c e

ln -s c d                         # символьная ссылка d -> c

echo catts > b/cat.txt            # файл со строкой
touch c/dog.txt                   # пустой файл

ln b/cat.txt e/f.txt              # жёсткая ссылка на b/cat.txt
head -c 500 /dev/urandom > e/g.bin   # 500 случайных байт
truncate -s 35 e/h.bin               # 35 нулевых байт

cd ..
ls -lR a
