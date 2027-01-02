CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

SRC = src/main.c src/vm.c src/loader.c
OBJ = $(SRC:.c=.o)
TARGET = qezvm
TEST_TARGET = build/native_call_test

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(TEST_TARGET): tests/native_call_test.c src/vm.c
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $^

test: all $(TEST_TARGET)
	@tmp=$$(mktemp); expected=$$(mktemp); trap 'rm -f "$$tmp" "$$expected"' EXIT; \
		./$(TEST_TARGET) > "$$tmp" && \
		printf 'native println\n' > "$$expected" && \
		cmp "$$expected" "$$tmp"
	@echo "ok   native OP_CALL print/println"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_TARGET)

.PHONY: all clean test