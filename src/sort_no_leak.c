#include <stdio.h>
#include <stdlib.h>

int input(int *a, int n);
void sort(int *a, int n);
void output(const int *a, int n);

int main() {
    int n, *data;

    if (scanf("%d", &n) != 1) {
        printf("n/a");
        return 0;
    }

    data = (int *)malloc(n * sizeof(int));
    if (data == NULL) {
        printf("n/a");
        return 0;
    }
    if (input(data, n) == 0) {
        sort(data, n);
        output(data, n);
    }

    free(data);

    return 0;
}

int input(int *a, int n) {
    int error = 0;
    char check;
    int finished = 0;
    int count = 0;
    int result = 0;

    for (int i = 0; i < n && !error && !finished; i++) {
        result = (scanf("%d%c", &a[i], &check));

        if (result != 2) {
            error = 1;

        } else {
            count++;

            if (check == ' ') {
            } else if (check == '\n' && i == n - 1) {
                finished = 1;
            } else if (check == '\n' && i < n - 1) {
                finished = 1;
                error = 1;
            } else {
                error = 1;
            }
        }
    }

    if (finished && count < n) {
        error = 1;
    }

    if (!error && !finished) {
        char extra;
        if (scanf("%c", &extra) == 1 && extra != '\n') {
            error = 1;
        }
    }

    if (error) {
        printf("n/a");
        result = 1;
    } else {
        result = 0;
    }

    return result;
}

void sort(int *a, int n) {
    for (int step = 0; step < n - 1; step++) {
        for (int pos = 0; pos < n - 1 - step; pos++) {
            if (a[pos] > a[pos + 1]) {
                int temp = a[pos];
                a[pos] = a[pos + 1];
                a[pos + 1] = temp;
            }
        }
    }
}

void output(const int *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d", a[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
}
