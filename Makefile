# See LICENSE file for copyright details

all:
	$(CC) ussh.c -o ussh -Wall -Wextra -pedantic

clean:
	rm -f *.o
	sudo rm -f /bin/ussh
install: all
	rm -f /bin/ussh 
	cp ussh /bin
debug:
	gcc ussh.c -g -o ussh -Wall -Wextra -pedantic
