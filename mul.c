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
   int i, j, k, i0, j0, k0;
    int tmp;
    int c0, c1, c2, c3, c4, c5, c6, c7;

    // 第一层分块：i0 和 j0 保证 C 的局部性
    for (i0 = 0; i0 < N; i0 += 8) {
        for (j0 = 0; j0 < N; j0 += 8) {
            
            // 1. 先把 C 的 8x8 块清零
            for (i = i0; i < i0 + 8; i++) {
                for (j = j0; j < j0 + 8; j++) {
                    C[i][j] = 0;
                }
            }
            
            // 2. 第三层分块：k0
            for (k0 = 0; k0 < M; k0 += 8) {
                for (i = i0; i < i0 + 8; i++) {
                    // 把 C 的一行 8 个元素读入寄存器变量，避免在 k 循环中反复读写 C
                    c0 = C[i][j0 + 0];
                    c1 = C[i][j0 + 1];
                    c2 = C[i][j0 + 2];
                    c3 = C[i][j0 + 3];
                    c4 = C[i][j0 + 4];
                    c5 = C[i][j0 + 5];
                    c6 = C[i][j0 + 6];
                    c7 = C[i][j0 + 7];
                    
                    // 计算累加
                    for (k = k0; k < k0 + 8; k++) {
                        tmp = A[i][k];  // A 连续读
                        c0 += tmp * B[k][j0 + 0]; // B 连续读
                        c1 += tmp * B[k][j0 + 1];
                        c2 += tmp * B[k][j0 + 2];
                        c3 += tmp * B[k][j0 + 3];
                        c4 += tmp * B[k][j0 + 4];
                        c5 += tmp * B[k][j0 + 5];
                        c6 += tmp * B[k][j0 + 6];
                        c7 += tmp * B[k][j0 + 7];
                    }
                    
                    // 把这 8 个累加结果一次性写回 C
                    C[i][j0 + 0] = c0;
                    C[i][j0 + 1] = c1;
                    C[i][j0 + 2] = c2;
                    C[i][j0 + 3] = c3;
                    C[i][j0 + 4] = c4;
                    C[i][j0 + 5] = c5;
                    C[i][j0 + 6] = c6;
                    C[i][j0 + 7] = c7;
                }
            }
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
