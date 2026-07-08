CC = gcc
CFLAGS = -Wall -Wextra -pthread
TARGET = mutex_demo
SOURCE = mutex_demo.c

# Default target
all: $(TARGET)

# Compilation rule
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	rm -f $(TARGET)

.PHONY: all run clean
