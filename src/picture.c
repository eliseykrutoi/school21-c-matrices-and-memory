#include "input.h"

enum { ROWS = 15, COLUMNS = 13 };
enum { FRAME = 1, LEAVES = 3, SUN = 6, TRUNK = 7 };

static void make_picture(int picture[ROWS][COLUMNS]) {
    const int sun[4][5] = {
        {0, SUN, SUN, SUN, SUN},
        {0, 0, SUN, SUN, SUN},
        {0, 0, SUN, SUN, SUN},
        {0, SUN, 0, 0, SUN}
    };

    for (int j = 0; j < COLUMNS; ++j) {
        picture[0][j] = picture[ROWS / 2][j] = picture[ROWS - 1][j] = FRAME;
    }
    for (int i = 0; i < ROWS; ++i) {
        picture[i][0] = picture[i][COLUMNS / 2] = picture[i][COLUMNS - 1] = FRAME;
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 5; ++j) picture[i + 1][j + 7] = sun[i][j];
    }

    for (int i = 2; i <= 5; ++i) {
        int inset = (i == 2 || i == 5) ? 1 : 0;
        for (int j = 2 + inset; j <= 5 - inset; ++j) picture[i][j] = LEAVES;
    }
    for (int i = 6; i <= 9; ++i) {
        if (i != ROWS / 2) picture[i][3] = picture[i][4] = TRUNK;
    }
    for (int j = 2; j <= 5; ++j) picture[10][j] = TRUNK;
}

int main(void) {
    int picture[ROWS][COLUMNS] = {0};
    make_picture(picture);
    for (int i = 0; i < ROWS; ++i) print_row(picture[i], COLUMNS);
    return 0;
}
