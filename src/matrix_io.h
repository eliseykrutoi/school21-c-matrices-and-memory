#ifndef MATRIX_IO_H
#define MATRIX_IO_H

#include <stddef.h>

typedef void (*MatrixReport)(int *const *matrix, size_t rows, size_t columns);

int run_matrix(MatrixReport report);

#endif
