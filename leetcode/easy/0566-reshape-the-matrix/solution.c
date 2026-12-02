#include <stdlib.h>

int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int m = matSize;
    int n = matColSize[0];

    // Illegal reshape: return a copy of the original matrix
    if (m * n != r * c) {
        *returnSize = m;
        *returnColumnSizes = (int*)malloc(m * sizeof(int));
        int** copy = (int**)malloc(m * sizeof(int*));

        for (int i = 0; i < m; i++) {
            copy[i] = (int*)malloc(n * sizeof(int));
            (*returnColumnSizes)[i] = n;
            for (int j = 0; j < n; j++) {
                copy[i][j] = mat[i][j];
            }
        }

        return copy;
    }

    // Legal reshape
    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** result = (int**)malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        result[i] = (int*)malloc(c * sizeof(int));
        (*returnColumnSizes)[i] = c;
    }

    for (int k = 0; k < m * n; k++) {
        result[k / c][k % c] = mat[k / n][k % n];
    }

    return result;
}