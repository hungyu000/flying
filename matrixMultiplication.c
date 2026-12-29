#include <stdlib.h>
#include "matrix.h"

float* matrixMultiplication(float* matrixA, float* matrixB, int rowsA, int colsA, int rowsB, int colsB) {
    if (matrixA == NULL || matrixB == NULL ||
        rowsA <= 0 || colsA <= 0 || rowsB <= 0 || colsB <= 0 ||
        colsA != rowsB) {
        return NULL;
    }

    size_t total = (size_t)rowsA * (size_t)colsB;
    float* result = (float*)malloc(total * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (int r = 0; r < rowsA; r++) {
        for (int c = 0; c < colsB; c++) {
            float sum = 0.0f;
            for (int k = 0; k < colsA; k++) {
                sum += matrixA[(size_t)r * (size_t)colsA + (size_t)k] *
                       matrixB[(size_t)k * (size_t)colsB + (size_t)c];
            }
            result[(size_t)r * (size_t)colsB + (size_t)c] = sum;
        }
    }

    return result;
}
