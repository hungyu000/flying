#include <stdlib.h>
#include "matrix.h"

float* matrixAddition(float* matrixA, float* matrixB, int rows, int cols) {
    if (matrixA == NULL || matrixB == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    int total = rows * cols;
    float* result = (float*)malloc((size_t)total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < total; i++) {
        result[i] = matrixA[i] + matrixB[i];
    }

    return result;
}
