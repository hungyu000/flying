
#include "matrix.h"
#include <stdlib.h>
#include <math.h>

// 1. Determinant of a 2x2 matrix
float det2x2(float* matrix) {
    if (matrix == NULL) {
        return NAN;
    }

    return matrix[0] * matrix[3]
         - matrix[1] * matrix[2];
}

// 2. Determinant of a 3x3 matrix
float det3x3(float* matrix) {
    if (matrix == NULL) {
        return NAN;
    }

    float minor1[4] = {
        matrix[4], matrix[5],
        matrix[7], matrix[8]
    };

    float minor2[4] = {
        matrix[3], matrix[5],
        matrix[6], matrix[8]
    };

    float minor3[4] = {
        matrix[3], matrix[4],
        matrix[6], matrix[7]
    };

    return matrix[0] * det2x2(minor1)
         - matrix[1] * det2x2(minor2)
         + matrix[2] * det2x2(minor3);
}

// 3. Adjoint matrix
float* Adjoint(float* matrix, int size) {
    if (matrix == NULL ||
        (size != 2 && size != 3)) {
        return NULL;
    }

    float* adj = malloc(size * size * sizeof(float));

    if (adj == NULL) {
        return NULL;
    }

    if (size == 2) {
        adj[0] = matrix[3];
        adj[1] = -matrix[1];
        adj[2] = -matrix[2];
        adj[3] = matrix[0];

        return adj;
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            float minor[4];
            int index = 0;

            for (int r = 0; r < size; r++) {
                for (int c = 0; c < size; c++) {
                    if (r != i && c != j) {
                        minor[index++] =
                            matrix[r * size + c];
                    }
                }
            }

            float sign =
                ((i + j) % 2 == 0) ? 1.0f : -1.0f;

            adj[j * size + i] =
                sign * det2x2(minor);
        }
    }

    return adj;
}

// 4. Inverse matrix
float* Inverse(float* matrix, int size) {
    if (matrix == NULL ||
        (size != 2 && size != 3)) {
        return NULL;
    }

    float det;

    if (size == 2) {
        det = det2x2(matrix);
    } else {
        det = det3x3(matrix);
    }

    if (det == 0.0f || !isfinite(det)) {
        return NULL;
    }

    float* result = Adjoint(matrix, size);

    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < size * size; i++) {
        result[i] /= det;
    }

    return result;
}
