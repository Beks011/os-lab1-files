all: create remove

create: create.c
	gcc -Wall -Wextra create.c -o create

remove: remove.c
	gcc -Wall -Wextra remove.c -o remove

clean:
	rm -f create remove
