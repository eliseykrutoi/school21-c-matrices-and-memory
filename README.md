# Matrices and Memory Management in C

**School 21 Intensive · D08T05 · Elisei Lebedev**

These five programs explore how C stores and processes two-dimensional data. The matrix programs use the same `matrix[i][j]` expression with four different memory layouts. What changes between layouts is who owns each block of memory and how the program releases it.

[Browse the original solutions](https://github.com/eliseykrutoi/school21-c-matrices-and-memory/tree/dbf97e2dc6b38cf284ee949919fe7c26b6c6efbf/src) · [See the current source](https://github.com/eliseykrutoi/school21-c-matrices-and-memory/tree/main/src)

## Four ways to store a matrix

The [shared matrix code](./src/matrix_io.c) gives each layout a table of row pointers. That lets both matrix programs use the same code to read and display values.

| Storage layout | Heap allocations for *r* rows | Cleanup |
| --- | ---: | --- |
| Fixed two-dimensional array | 0 | The array and row pointers go out of scope together. |
| Separately allocated rows | *r* + 1 | Free each allocated row, then the pointer table. |
| Contiguous data with a separate pointer table | 2 | Free the data block and the table once each. |
| Pointer table and data in one allocation | 1 | Free the original allocation once. The row pointers refer to locations inside it. |

### What happens if a row allocation fails?

In my original implementation, the error handler freed the rows and the pointer table, but the loop could continue and write through the freed table. The revised loop stops immediately. It counts every row it owns, including a partially filled row, so the same cleanup code handles allocation failures and malformed input.

## Programs

| Source | Focus of the revision |
| --- | --- |
| [matrix.c](./src/matrix.c) | Check the fixed array bounds and validate allocation sizes before multiplying dimensions. |
| [matrix_extended.c](./src/matrix_extended.c) | Compute row maxima and column minima with one implementation across all four layouts. |
| [picture.c](./src/picture.c) | Draw a tree and sun using a two-dimensional array with named values for the frame, leaves, trunk and sun. |
| [sort.c](./src/sort.c) and [sort_no_leak.c](./src/sort_no_leak.c) | Keep both original executable names and share one [bubble sort implementation](./src/sorting.h). |

The two original sorting files were identical. Both already freed their arrays. The revision adds size checks and stops sorting after a pass with no swaps.

## Build and run

Use a C11 compiler such as Clang or GCC and GNU Make. From the repository root, build all five programs and display the picture.

```sh
make
./build/picture
```

The other programs read from standard input. Run them individually.

```sh
./build/matrix
./build/matrix_extended
./build/sort
./build/sort_no_leak
```

Run `make clean` to remove the compiled programs.

## Verification

- **463 local checks** passed in both a standard build and a Clang build with AddressSanitizer and UndefinedBehaviorSanitizer. These covered rectangular matrices, boundary sizes, invalid input, sorting and all 195 cells of the original picture.
- **60 additional checks** tracked allocations and releases. They included 20 simulated allocation failures across the matrix and sorting programs. Every tracked allocation was released.

[Previous project · Arrays and Statistics in C](https://github.com/eliseykrutoi/school21-c-arrays-and-statistics)
