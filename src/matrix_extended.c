#include <stdio.h>

#include "matrix_io.h"

static void print_extrema(int *const *matrix, size_t rows, size_t columns) {
    for (size_t i = 0; i < rows; ++i) {
        int maximum = matrix[i][0];
        for (size_t j = 1; j < columns; ++j) {
            if (matrix[i][j] > maximum) maximum = matrix[i][j];
        }
        if (i) putchar(' ');
        printf("%d", maximum);
    }
    putchar('\n');

    for (size_t j = 0; j < columns; ++j) {
        int minimum = matrix[0][j];
        for (size_t i = 1; i < rows; ++i) {
            if (matrix[i][j] < minimum) minimum = matrix[i][j];
        }
        if (j) putchar(' ');
        printf("%d", minimum);
    }
    putchar('\n');
}

int main(void) {
    return run_matrix(print_extrema);
}
