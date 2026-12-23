CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -O2
all: sentinel tests
sentinel: src/main.c src/ring_buffer.c src/sensor_monitor.c
	$(CC) $(CFLAGS) -o sentinel src/main.c src/ring_buffer.c src/sensor_monitor.c -lm
tests: tests/test_main.c src/ring_buffer.c src/sensor_monitor.c
	$(CC) $(CFLAGS) -o test_runner tests/test_main.c src/ring_buffer.c src/sensor_monitor.c -lm
clean:
	rm -f sentinel test_runner
