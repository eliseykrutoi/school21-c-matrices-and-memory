#include "matrix_io.h"

#include <stdlib.h>

#include "input.h"

enum { FIXED = 1, SEPARATE_ROWS, CONTIGUOUS, PACKED, FIXED_LIMIT = 100 };

static bool read_row(int *row, size_t columns, bool last_row) {
    for (size_t j = 0; j < columns; ++j) {
        if (!read_int(&row[j], last_row && j == columns - 1)) return false;
    }
    return true;
}

static void display(int **matrix, size_t rows, size_t columns, MatrixReport report) {
    for (size_t i = 0; i < rows; ++i) print_row(matrix[i], columns);
    if (report) report(matrix, rows, columns);
}

static bool fixed_matrix(size_t rows, size_t columns, MatrixReport report) {
    if (rows > FIXED_LIMIT || columns > FIXED_LIMIT) return false;
    int data[FIXED_LIMIT][FIXED_LIMIT];
    int *matrix[FIXED_LIMIT];
    for (size_t i = 0; i < rows; ++i) {
        matrix[i] = data[i];
        if (!read_row(matrix[i], columns, i == rows - 1)) return false;
    }
    display(matrix, rows, columns, report);
    return true;
}

static bool dynamic_matrix(int mode, size_t rows, size_t columns, MatrixReport report) {
    if (rows > PTRDIFF_MAX / sizeof(int *) ||
        columns > PTRDIFF_MAX / sizeof(int) / rows) return false;

    size_t table_bytes = rows * sizeof(int *);
    size_t data_bytes = rows * columns * sizeof(int);
    size_t allocation = table_bytes;
    if (mode == PACKED) {
        /* Align the first integer after the row pointers. */
        const size_t alignment = _Alignof(int);
        table_bytes += (alignment - table_bytes % alignment) % alignment;
        if (table_bytes > (size_t)PTRDIFF_MAX - data_bytes) return false;
        allocation = table_bytes + data_bytes;
    }

    int **matrix = malloc(allocation);
    if (!matrix) return false;
    int *data = NULL;
    if (mode == PACKED) {
        data = (int *)((unsigned char *)matrix + table_bytes);
    } else if (mode == CONTIGUOUS) {
        data = malloc(data_bytes);
        if (!data) {
            free(matrix);
            return false;
        }
    }

    /* Count owned rows separately so a failed read also frees the current row. */
    size_t owned_rows = 0;
    size_t i = 0;
    for (; i < rows; ++i) {
        if (mode == SEPARATE_ROWS) {
            matrix[i] = malloc(columns * sizeof(int));
            if (!matrix[i]) break;
            ++owned_rows;
        } else {
            matrix[i] = data + i * columns;
        }
        if (!read_row(matrix[i], columns, i == rows - 1)) break;
    }

    bool complete = i == rows;
    if (complete) display(matrix, rows, columns, report);
    for (size_t r = 0; r < owned_rows; ++r) free(matrix[r]);
    if (mode == CONTIGUOUS) free(data);
    free(matrix);
    return complete;
}

int run_matrix(MatrixReport report) {
    int mode;
    size_t rows, columns;
    if (read_int(&mode, false) && mode >= FIXED && mode <= PACKED &&
        read_size(&rows, false) && read_size(&columns, true)) {
        bool ok = mode == FIXED ? fixed_matrix(rows, columns, report)
                                : dynamic_matrix(mode, rows, columns, report);
        if (ok) return EXIT_SUCCESS;
    }
    puts("n/a");
    return EXIT_FAILURE;
}
