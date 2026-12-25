CC = gcc
CFLAGS = -std=c17 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS = -Iinclude -MMD -MP
CORE = src/stack.o src/input.o src/insertion.o src/merge.o
ifeq ($(OS),Windows_NT)
EXT = .exe
RUN =
else
RUN = ./
endif

.PHONY: all data bench test clean run
all: lab3$(EXT)


lab3$(EXT): src/main.o src/program.o $(CORE)
	$(CC) $(LDFLAGS) $^ -o $@

run: lab3$(EXT)
	$(RUN)lab3$(EXT)
	
benchmark$(EXT): tools/benchmark.o $(CORE)
	$(CC) $(LDFLAGS) $^ -o $@

generate$(EXT): tools/generate.o
	$(CC) $(LDFLAGS) $^ -o $@

data: generate$(EXT)
	$(RUN)generate$(EXT)

bench: benchmark$(EXT)
	$(RUN)benchmark$(EXT) > results/times-local.csv

test_stack$(EXT): tests/test_stack.o src/stack.o
	$(CC) $(LDFLAGS) $^ -o $@

test_sort$(EXT): tests/test_sort.o $(CORE)
	$(CC) $(LDFLAGS) $^ -o $@

test: test_stack$(EXT) test_sort$(EXT)
	$(RUN)test_stack$(EXT)
	$(RUN)test_sort$(EXT)

FILES = $(wildcard src/*.o src/*.d tests/*.o tests/*.d tools/*.o tools/*.d) lab3$(EXT) generate$(EXT) benchmark$(EXT) test_stack$(EXT) test_sort$(EXT)
clean:
ifeq ($(OS),Windows_NT)
	-del /Q $(subst /,\,$(FILES))
else
	rm -f $(FILES)
endif

-include $(wildcard src/*.d tools/*.d tests/*.d)
