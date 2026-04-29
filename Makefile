CC = gcc
CFLAGS = -Wall -Wextra -pedantic -g
LIBS = -lncurses
TARGET = calendar
SRC = src/main.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)

run: clean $(TARGET)
	./$(TARGET)

.PHONY: clean run
