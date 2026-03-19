CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
TARGET = test_string

OBJS = test_string.o string.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

test_string.o: test_string.c string.h
	$(CC) $(CFLAGS) -c test_string.c

string.o: string.c string.h
	$(CC) $(CFLAGS) -c string.c

clean:
	rm -f $(OBJS) $(TARGET)

# Build with address sanitizer for memory error detection
sanitize:
	$(CC) $(CFLAGS) -fsanitize=address -o $(TARGET) test_string.c string.c

.PHONY: all clean sanitize
