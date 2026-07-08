CC = gcc
CFLAGS = -Wall -Wextra -pthread
TARGETS = shared_memory_ipc multi_process_ipc

all: $(TARGETS)

shared_memory_ipc: shared_memory_ipc.c
	$(CC) $(CFLAGS) -o shared_memory_ipc shared_memory_ipc.c

multi_process_ipc: multi_process_ipc.c
	$(CC) $(CFLAGS) -o multi_process_ipc multi_process_ipc.c

run: all
	@echo "=== Running shared_memory_ipc (basic IPC) ==="
	./shared_memory_ipc
	@echo ""
	@echo "=== Running multi_process_ipc (advanced IPC) ==="
	./multi_process_ipc

clean:
	rm -f $(TARGETS)
	ipcrm -a 2>/dev/null || true

.PHONY: all run clean
