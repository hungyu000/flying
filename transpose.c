#include "matrix.h"
#include <stdlib.h>

// 5. Matrix transpose
float* matrixTranspose(float* matrix, int rows, int cols) {
    if (matrix == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    float* result = malloc((size_t)rows * (size_t)cols * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            result[c * rows + r] = matrix[r * cols + c];
        }
    }

    return result;
}