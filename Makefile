CC=gcc
CFLAGS=-Wall -O2
SRC=src/lexer.c
OUT=lexer

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC)

clean:
	rm -f $(OUT)
