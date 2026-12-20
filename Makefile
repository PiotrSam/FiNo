GAME_OBJS = main.o file.o cursy.o petle.o story.o

DESTDIR = .

CXX ?= g++
#INSTALL = install
CXXFLAGS ?= -Wall -O2
LDFLAGS ?= -s
LDLIBS = -lncurses

.PHONY: all clean
all: FiNo

$(GAME_OBJS): def.h
file.o petle.o: klasa_hero.h

%.o: %.c
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -x c++ -c $< -o $@

FiNo: $(GAME_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(GAME_OBJS) FiNo
