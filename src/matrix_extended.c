#include <stdio.h>
#include <stdlib.h>

int static_input(int matrix[100][100], int rows, int columns);
int dynamic_input(int **matrix, int rows, int columns);
int **first_type_memory(int rows, int columns);
int **second_type_memory(int rows, int columns);
int **third_type_memory(int rows, int columns);
void free_first_type(int **matrix, int rows);
void free_second_type(int **matrix);
void free_third_type(int **matrix);
void static_output(const int matrix[100][100], int rows, int columns);
void dynamic_output(int **matrix, int rows, int columns);
void max_finder_dynamic(int **matrix, int rows, int columns);
void max_finder_static(const int matrix[100][100], int rows, int columns);
void min_finder_static(const int matrix[100][100], int rows, int columns);
void min_finder_dynamic(int **matrix, int rows, int columns);

int main() {
    int **dynamic_matrix = NULL;
    int rows;
    int columns;
    int memory_type;
    int error = 0;
    char check;

    scanf("%d", &memory_type);
    if (scanf("%d %d%c", &rows, &columns, &check) != 3 || check != '\n') {
        error = 1;
    } else if (rows <= 0 || columns <= 0) {
        error = 1;
    } else {
        if (memory_type == 1) {
            int static_matrix[100][100];
            if (static_input(static_matrix, rows, columns) == 1) {
                error = 1;
            } else {
                static_output(static_matrix, rows, columns);
                printf("\n");
                max_finder_static(static_matrix, rows, columns);
                min_finder_static(static_matrix, rows, columns);
            }
        } else if (memory_type == 2) {
            dynamic_matrix = first_type_memory(rows, columns);
            if (dynamic_matrix == NULL) {
                error = 1;
            } else if (dynamic_input(dynamic_matrix, rows, columns)) {
                error = 1;
            } else {
                dynamic_output(dynamic_matrix, rows, columns);
                printf("\n");
                max_finder_dynamic(dynamic_matrix, rows, columns);
                min_finder_dynamic(dynamic_matrix, rows, columns);
            }
            free_first_type(dynamic_matrix, rows);
        } else if (memory_type == 3) {
            dynamic_matrix = second_type_memory(rows, columns);
            if (dynamic_matrix == NULL) {
                error = 1;
            } else if (dynamic_input(dynamic_matrix, rows, columns)) {
                error = 1;
            } else {
                dynamic_output(dynamic_matrix, rows, columns);
                printf("\n");
                max_finder_dynamic(dynamic_matrix, rows, columns);
                min_finder_dynamic(dynamic_matrix, rows, columns);
            }
            free_second_type(dynamic_matrix);
        } else if (memory_type == 4) {
            dynamic_matrix = third_type_memory(rows, columns);
            if (dynamic_matrix == NULL) {
                error = 1;
            } else if (dynamic_input(dynamic_matrix, rows, columns)) {
                error = 1;
            } else {
                dynamic_output(dynamic_matrix, rows, columns);
                printf("\n");
                max_finder_dynamic(dynamic_matrix, rows, columns);
                min_finder_dynamic(dynamic_matrix, rows, columns);
            }
            free_third_type(dynamic_matrix);
        } else {
            error = 1;
        }
    }

    if (error) {
        printf("n/a");
    }

    return 0;
}

int static_input(int matrix[100][100], int rows, int columns) {
    int error = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                error = 1;
            }
        }
    }
    return error;
}

int dynamic_input(int **matrix, int rows, int columns) {
    int error = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                error = 1;
            }
        }
    }
    return error;
}

int **first_type_memory(int rows, int columns) {
    int error = 0;

    int **matrix = malloc(rows * sizeof(int *));

    if (matrix == NULL) {
        error = 1;
    }

    if (!error) {
        for (int i = 0; i < rows; i++) {
            matrix[i] = malloc(columns * sizeof(int));
            if (matrix[i] == NULL) {
                for (int j = 0; j < i; j++) {
                    free(matrix[j]);
                }
                free(matrix);
                error = 1;
            }
        }
    }

    if (error) {
        matrix = NULL;
    }

    return matrix;
}

int **second_type_memory(int rows, int columns) {
    int **matrix = malloc(rows * sizeof(int *));
    int *data_block = NULL;

    if (matrix != NULL) {
        data_block = malloc(rows * columns * sizeof(int));
    }

    if (matrix != NULL && data_block != NULL) {
        for (int i = 0; i < rows; i++) {
            matrix[i] = data_block + (i * columns);
        }
    } else {
        free(matrix);
        matrix = NULL;
    }

    return matrix;
}

int **third_type_memory(int rows, int columns) {
    int **matrix = malloc(rows * sizeof(int *) + rows * columns * sizeof(int));

    if (matrix != NULL) {
        int *data_block = (int *)((char *)matrix + rows * sizeof(int *));

        for (int i = 0; i < rows; i++) {
            matrix[i] = data_block + (i * columns);
        }
    }

    return matrix;
}

void free_first_type(int **matrix, int rows) {
    if (matrix != NULL) {
        for (int i = 0; i < rows; i++) {
            free(matrix[i]);
        }
        free(matrix);
    }
}

void free_second_type(int **matrix) {
    if (matrix != NULL) {
        free(matrix[0]);
        free(matrix);
    }
}

void free_third_type(int **matrix) {
    if (matrix != NULL) {
        free(matrix);
    }
}

void static_output(const int matrix[100][100], int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (j == columns - 1) {
                printf("%d", matrix[i][j]);
            } else {
                printf("%d ", matrix[i][j]);
            }
        }
        if (i < rows - 1) {
            printf("\n");
        }
    }
}

void dynamic_output(int **matrix, int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (j == columns - 1) {
                printf("%d", matrix[i][j]);
            } else {
                printf("%d ", matrix[i][j]);
            }
        }
        if (i < rows - 1) {
            printf("\n");
        }
    }
}

void max_finder_static(const int matrix[100][100], int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        int max = matrix[i][0];
        for (int j = 1; j < columns; j++) {
            if (matrix[i][j] > max) {
                max = matrix[i][j];
            }
        }
        if (i < rows - 1) {
            printf("%d ", max);
        } else {
            printf("%d", max);
        }
    }
    printf("\n");
}

void max_finder_dynamic(int **matrix, int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        int max = matrix[i][0];
        for (int j = 1; j < columns; j++) {
            if (matrix[i][j] > max) {
                max = matrix[i][j];
            }
        }
        if (i < rows - 1) {
            printf("%d ", max);
        } else {
            printf("%d", max);
        }
    }
    printf("\n");
}

void min_finder_static(const int matrix[100][100], int rows, int columns) {
    for (int j = 0; j < columns; j++) {
        int min = matrix[0][j];
        for (int i = 1; i < rows; i++) {
            if (matrix[i][j] < min) {
                min = matrix[i][j];
            }
        }
        if (j < columns - 1) {
            printf("%d ", min);
        } else {
            printf("%d", min);
        }
    }
    printf("\n");
}

void min_finder_dynamic(int **matrix, int rows, int columns) {
    for (int j = 0; j < columns; j++) {
        int min = matrix[0][j];
        for (int i = 1; i < rows; i++) {
            if (matrix[i][j] < min) {
                min = matrix[i][j];
            }
        }
        if (j < columns - 1) {
            printf("%d ", min);
        } else {
            printf("%d", min);
        }
    }
}
