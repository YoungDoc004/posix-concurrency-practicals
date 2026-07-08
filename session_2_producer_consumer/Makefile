CC = gcc
CFLAGS = -Wall -Wextra -pthread
TARGET = producer_consumer

all: $(TARGET)

$(TARGET): producer_consumer.c
	$(CC) $(CFLAGS) -o $(TARGET) producer_consumer.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
