CC = gcc

CFLAGS = -Wall -Wextra -g

SRC = src/linked-list.c

TEST = tests/test-linked-list.c

TARGET = program

TEST_TARGET = test-program

all:
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $(TARGET)

test:
	$(CC) $(CFLAGS) $(TEST) $(SRC) -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)