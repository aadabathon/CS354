CC = gcc
CFLAGS = -Wall -m32 -std=gnu99 -O0

all: my_c_signal_handler send_signal my_div0_handler

my_c_signal_handler: my_c_signal_handler.c
	$(CC) $(CFLAGS) $< -o $@

send_signal: send_signal.c
	$(CC) $(CFLAGS) $< -o $@

my_div0_handler: my_div0_handler.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f my_c_signal_handler send_signal my_div0_handler


.PHONY: all clean
