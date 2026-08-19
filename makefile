CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = shellforge

SRC = src/lexer.c \
      src/token.c \
      src/parser.c \
      src/main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -lreadline

clean:
	rm -f $(TARGET)
