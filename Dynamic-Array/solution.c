#include <stdio.h>
#include <stdlib.h>

int* dynamicArray(int n, int queries_rows, int queries_columns, int** queries, int* result_count) {
    int **arr = calloc(n, sizeof(int*));
    int *sizes = calloc(n, sizeof(int));
    int *capacity = calloc(n, sizeof(int));

    int lastAnswer = 0;
    int *result = malloc(queries_rows * sizeof(int));
    int count = 0;

    for (int i = 0; i < queries_rows; i++) {
        int type = queries[i][0];
        int x = queries[i][1];
        int y = queries[i][2];

        int idx = (x ^ lastAnswer) % n;

        if (type == 1) {
            if (sizes[idx] == capacity[idx]) {
                capacity[idx] = (capacity[idx] == 0) ? 1 : capacity[idx] * 2;
                arr[idx] = realloc(arr[idx], capacity[idx] * sizeof(int));
            }

            arr[idx][sizes[idx]] = y;
            sizes[idx]++;
        }
        else {
            lastAnswer = arr[idx][y % sizes[idx]];
            result[count++] = lastAnswer;
        }
    }

    *result_count = count;

    for (int i = 0; i < n; i++) {
        free(arr[i]);
    }

    free(arr);
    free(sizes);
    free(capacity);

    return result;
}
