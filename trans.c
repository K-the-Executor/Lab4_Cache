/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
        int i, j, ii, k;
    int a0, a1, a2, a3, a4, a5, a6, a7;
    int b0, b1, b2, b3;

    if (M == 64 && N == 64) {
        for (i = 0; i < 64; i += 8) {
            for (j = 0; j < 64; j += 8) {
                for (ii = j; ii < j + 4; ii++) {
                    a0 = A[ii][i];
                    a1 = A[ii][i + 1];
                    a2 = A[ii][i + 2];
                    a3 = A[ii][i + 3];
                    a4 = A[ii][i + 4];
                    a5 = A[ii][i + 5];
                    a6 = A[ii][i + 6];
                    a7 = A[ii][i + 7];
                    B[i][ii] = a0;
                    B[i][ii + 4] = a4;
                    B[i + 1][ii] = a1;
                    B[i + 1][ii + 4] = a5;
                    B[i + 2][ii] = a2;
                    B[i + 2][ii + 4] = a6;
                    B[i + 3][ii] = a3;
                    B[i + 3][ii + 4] = a7;
                }

                for (ii = i; ii < i + 4; ii++) {
                    b0 = B[ii][j + 4];
                    b1 = B[ii][j + 5];
                    b2 = B[ii][j + 6];
                    b3 = B[ii][j + 7];
                    a0 = A[j + 4][ii];
                    a1 = A[j + 5][ii];
                    a2 = A[j + 6][ii];
                    a3 = A[j + 7][ii];
                    B[ii][j + 4] = a0;
                    B[ii][j + 5] = a1;
                    B[ii][j + 6] = a2;
                    B[ii][j + 7] = a3;
                    B[ii + 4][j] = b0;
                    B[ii + 4][j + 1] = b1;
                    B[ii + 4][j + 2] = b2;
                    B[ii + 4][j + 3] = b3;
                }

                for (ii = i + 4; ii < i + 8; ii++) {
                    a0 = A[j + 4][ii];
                    a1 = A[j + 5][ii];
                    a2 = A[j + 6][ii];
                    a3 = A[j + 7][ii];
                    B[ii][j + 4] = a0;
                    B[ii][j + 5] = a1;
                    B[ii][j + 6] = a2;
                    B[ii][j + 7] = a3;
                }
            }
        }
        return;
    }

    if (M == 32 && N == 32) {
        for (i = 0; i < N; i += 8) {
            for (j = 0; j < M; j += 8) {
                for (ii = i; ii < N && ii < i + 8; ii++) {
                    a2 = -1;
                    for (k = j; k < M && k < j + 8; k++) {
                        a0 = A[ii][k];
                        if (ii == k) {
                            a2 = k;
                            a1 = a0;
                        } else {
                            B[k][ii] = a0;
                        }
                    }
                    if (a2 >= 0)
                        B[a2][ii] = a1;
                }
            }
        }
        return;
    }

    if (M == 61 && N == 67) {
        for (i = 0; i < N; i += 16) {
            for (j = 0; j < M; j += 16) {
                for (k = j; k < M && k < j + 16; k++) {
                    for (ii = i; ii < N && ii < i + 16; ii++) {
                        a0 = A[ii][k];
                        B[k][ii] = a0;
                    }
                }
            }
        }
        return;
    }

    for (i = 0; i < N; i += 16) {
        for (j = 0; j < M; j += 16) {
            for (ii = i; ii < N && ii < i + 16; ii++) {
                a2 = -1;
                for (k = j; k < M && k < j + 16; k++) {
                    a0 = A[ii][k];
                    if (ii == k) {
                        a2 = k;
                        a1 = a0;
                    } else {
                        B[k][ii] = a0;
                    }
                }
                if (a2 >= 0)
                    B[a2][ii] = a1;
            }
        }
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

