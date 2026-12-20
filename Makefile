CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

PROGRAMS = matrix matrix_extended picture sort sort_no_leak
BINARIES = $(addprefix build/,$(PROGRAMS))

.PHONY: all clean
all: $(BINARIES)

build/matrix build/matrix_extended: build/%: src/%.c src/matrix_io.c src/matrix_io.h src/input.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< src/matrix_io.c $(LDFLAGS) $(LDLIBS) -o $@

build/sort build/sort_no_leak: src/sorting.h

build/%: src/%.c src/input.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

build:
	mkdir -p $@

clean:
	$(RM) $(BINARIES)
