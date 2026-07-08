CC = gcc
CFLAGS = -Wall -Wextra -pthread
TARGET = mutex_demo

all: $(TARGET)

$(TARGET): mutex_demo.c
	$(CC) $(CFLAGS) -o $(TARGET) mutex_demo.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
