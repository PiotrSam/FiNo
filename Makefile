GAME_OBJS = main.o file.o cursy.o petle.o story.o

DESTDIR = .

CC = g++
#INSTALL = install
CFLAGS = -s -Wall -O2
LDFLAGS = -lncurses

all: FiNo

%.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

FiNo: $(GAME_OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^



clean:
	rm -f *.o FiNo
