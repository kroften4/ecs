CC = gcc
CFLAGS = -std=gnu23 -Iinclude
CFLAGS += -Wall -Wextra -Wpedantic
LFLAGS = 

ifdef DEBUG
	CFLAGS += -ggdb -O0 -D DEBUG
else
	CFLAGS += -O1 -D NDEBUG
endif

SRC = $(shell find src -name '*.c')
OBJ = $(patsubst src/%.c, build/src/%.o, $(SRC))

.PHONY: all clean

all: bin/main

build/src/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

bin/main: $(OBJ)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $^ -o $@ $(LFLAGS)

clean:
	rm -r bin/* build/*
