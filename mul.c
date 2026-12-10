/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, ii, jj;
    int sum[15];
    int value;

    if (N % 2 != 0 || N % 8 != 0) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                sum[0] = 0;
                for (k = 0; k < M; k++)
                    sum[0] += A[i][k] * B[k][j];
                C[i][j] = sum[0];
            }
        }
        return;
    }

    for (ii = 0; ii < N; ii += 2) {
        for (jj = 0; jj < N; jj += 8) {
            for (j = 0; j < 8; j++)
                sum[j] = 0;
            for (j = 0; j < 7; j++)
                sum[8 + j] = 0;
            C[ii + 1][jj + 7] = 0;

            for (k = 0; k < M; k++) {
                if (k / 8 == jj / 8 && k % 8 == (ii + 1) % 8) {
                    for (j = 0; j < 8; j++)
                        sum[j] += A[ii][k] * B[k][jj + j];
                    value = A[ii + 1][k];
                    for (j = 0; j < 7; j++)
                        sum[8 + j] += value * B[k][jj + j];
                    value *= B[k][jj + 7];
                    C[ii + 1][jj + 7] += value;
                } else {
                    value = A[ii][k];
                    for (j = 0; j < 8; j++)
                        sum[j] += value * B[k][jj + j];
                    for (j = 0; j < 7; j++)
                        sum[8 + j] += A[ii + 1][k] * B[k][jj + j];
                    value = A[ii + 1][k] * B[k][jj + 7];
                    C[ii + 1][jj + 7] += value;
                }
            }

            for (j = 0; j < 8; j++)
                C[ii][jj + j] = sum[j];
            for (j = 0; j < 7; j++)
                C[ii + 1][jj + j] = sum[8 + j];
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
