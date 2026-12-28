
#include "matrix.h"
#include <stdlib.h>

// Moore-Penrose pseudoinverse for full-rank matrices
float* pseudoInverse(float* matrix, int rows, int cols) {
    if (matrix == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    int size = (rows < cols) ? rows : cols;

    // Inverse currently supports 2x2 and 3x3 matrices.
    if (size > 3) {
        return NULL;
    }

    float* gram = calloc(size * size, sizeof(float));

    if (gram == NULL) {
        return NULL;
    }

    // Calculate A^T * A or A * A^T.
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (rows >= cols) {
                for (int k = 0; k < rows; k++) {
                    gram[i * size + j] +=
                        matrix[k * cols + i] *
                        matrix[k * cols + j];
                }
            } else {
                for (int k = 0; k < cols; k++) {
                    gram[i * size + j] +=
                        matrix[i * cols + k] *
                        matrix[j * cols + k];
                }
            }
        }
    }

    float* inv;

    if (size == 1) {
        if (gram[0] == 0.0f) {
            free(gram);
            return NULL;
        }

        gram[0] = 1.0f / gram[0];
        inv = gram;
    } else {
        inv = Inverse(gram, size);
        free(gram);
    }

    if (inv == NULL) {
        return NULL;
    }

    float* result = calloc(
        (size_t)cols * rows, sizeof(float)
    );

    if (result == NULL) {
        free(inv);
        return NULL;
    }

    // Calculate the pseudoinverse.
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            for (int k = 0; k < size; k++) {
                if (rows >= cols) {
                    result[i * rows + j] +=
                        inv[i * size + k] *
                        matrix[j * cols + k];
                } else {
                    result[i * rows + j] +=
                        matrix[k * cols + i] *
                        inv[k * size + j];
                }
            }
        }
    }

    free(inv);

    return result;
}
