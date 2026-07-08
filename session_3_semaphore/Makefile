CC = gcc
CFLAGS = -Wall -Wextra -pthread
TARGET = semaphore_demo

all: $(TARGET)

$(TARGET): semaphore_demo.c
	$(CC) $(CFLAGS) -o $(TARGET) semaphore_demo.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
