#ifndef INPUT_H
#define INPUT_H

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Parse the magnitude as unsigned so INT_MIN is representable. */
static inline bool read_int(int *value, bool last_on_line) {
    int ch;
    do {
        ch = getchar();
    } while (isspace(ch));

    bool negative = ch == '-';
    if (negative || ch == '+') ch = getchar();
    if (!isdigit(ch)) return false;

    unsigned int limit = negative ? 0u - (unsigned int)INT_MIN : (unsigned int)INT_MAX;
    unsigned int magnitude = 0;
    while (isdigit(ch)) {
        unsigned int digit = (unsigned int)(ch - '0');
        if (magnitude > (limit - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
        ch = getchar();
    }
    if (ch != EOF && !isspace(ch)) return false;
    if (last_on_line) {
        while (ch != '\n' && isspace(ch)) ch = getchar();
        if (ch != '\n' && ch != EOF) return false;
    }
    if (ferror(stdin)) return false;

    if (negative) {
        *value = magnitude == limit ? INT_MIN : -(int)magnitude;
    } else {
        *value = (int)magnitude;
    }
    return true;
}

static inline bool read_size(size_t *size, bool last_on_line) {
    int value;
    if (!read_int(&value, last_on_line) || value <= 0) return false;
    *size = (size_t)value;
    return true;
}

static inline void print_row(const int *values, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        if (i) putchar(' ');
        printf("%d", values[i]);
    }
    putchar('\n');
}

#endif
