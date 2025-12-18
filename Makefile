# ===============================
# Library Data Manager - Makefile
# ===============================

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.

SRC = library.c examples/main.c
OUT = test

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: $(OUT)
	$(OUT)

clean:
	del $(OUT).exe 2>nul || rm -f $(OUT)

.PHONY: all run clean
