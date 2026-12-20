#ifndef SORTING_H
#define SORTING_H

#include <stdlib.h>

#include "input.h"

static void bubble_sort(int *values, size_t count) {
    for (size_t end = count; end > 1; --end) {
        bool swapped = false;
        for (size_t i = 1; i < end; ++i) {
            if (values[i - 1] > values[i]) {
                int temp = values[i - 1];
                values[i - 1] = values[i];
                values[i] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

static int run_sort(void) {
    size_t count;
    if (!read_size(&count, false) || count > PTRDIFF_MAX / sizeof(int)) {
        puts("n/a");
        return EXIT_FAILURE;
    }
    int *values = malloc(count * sizeof(*values));
    if (!values) {
        puts("n/a");
        return EXIT_FAILURE;
    }

    size_t i = 0;
    while (i < count && read_int(&values[i], i == count - 1)) ++i;
    if (i == count) {
        bubble_sort(values, count);
        print_row(values, count);
    } else {
        puts("n/a");
    }
    free(values);
    return i == count ? EXIT_SUCCESS : EXIT_FAILURE;
}

#endif
