GAME_OBJS = main.o file.o cursy.o petle.o story.o

CC ?= cc
#INSTALL = install
CFLAGS ?= -std=c99 -Wall -Wextra -O2
LDFLAGS ?= -s
LDLIBS = -lncurses

.PHONY: all clean
all: FiNo

$(GAME_OBJS): def.h

FiNo: $(GAME_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(GAME_OBJS) FiNo
