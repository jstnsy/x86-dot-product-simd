#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <windows.h>

#define NUM_RUNS 20
#define NUM_SIZES 3

extern void dotProductASM(float* A, float* B, int n, float* sdot);
void dotProductC(float* A, float* B, int n, float* sdot);

int main()
{
    int sizes[NUM_SIZES] =
    {
        1 << 20,
        1 << 24,
        1 << 28
    };

    LARGE_INTEGER frequency, start, end;

    QueryPerformanceFrequency(&frequency);
    srand((unsigned)time(NULL));

    for (int size = 0; size < NUM_SIZES; size++)
    {
        int n = sizes[size];

        printf("Vector Size: %d\n", n);

        float* A = (float*)malloc(n * sizeof(float));
        float* B = (float*)malloc(n * sizeof(float));

        if (A == NULL || B == NULL)
        {
            printf("Memory allocation failed.\n");
			return 1;
        }

		for (int i = 0; i < n; i++)     // initiliaze vectors with random values
        {
            A[i] = (float)rand() / RAND_MAX;
            B[i] = (float)rand() / RAND_MAX;
        }

        float sdotC = 0.0f;
        float sdotASM = 0.0f;

        double cTime = 0.0;
        double asmTime = 0.0;

        // Run C kernel 20 times
        for (int run = 0; run < NUM_RUNS; run++)
        {
            sdotC = 0.0f;

            QueryPerformanceCounter(&start);

            dotProductC(A, B, n, &sdotC);

            QueryPerformanceCounter(&end);

            cTime += ((double)(end.QuadPart - start.QuadPart) * 1000.0) / frequency.QuadPart;
        }

        // Run ASM kernel 20 times
        for (int run = 0; run < NUM_RUNS; run++)
        {
            sdotASM = 0.0f;
            
            QueryPerformanceCounter(&start);

            dotProductASM(A, B, n, &sdotASM);

            QueryPerformanceCounter(&end);

            asmTime += ((double)(end.QuadPart - start.QuadPart) * 1000.0) / frequency.QuadPart;
        }

        printf("\nC Result      : %.6f\n", sdotC);
        printf("ASM Result    : %.6f\n", sdotASM);

        if (fabsf(sdotC - sdotASM) < 1e-2f)
            printf("Correctness   : PASS\n");
        else
            printf("Correctness   : FAIL\n");

        printf("\nAverage C Time   : %.6f ms\n", cTime / NUM_RUNS);
        printf("Average ASM Time : %.6f ms\n", asmTime / NUM_RUNS);

        free(A);
        free(B);
        printf("\n----------------------------------------\n");
    }

    return 0;
}