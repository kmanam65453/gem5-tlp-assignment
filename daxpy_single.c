#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define VECTOR_SIZE 1000000

int main() {
    double *x, *y;
    double a = 2.5;

    x = (double*)malloc(VECTOR_SIZE * sizeof(double));
    y = (double*)malloc(VECTOR_SIZE * sizeof(double));

    if (x == NULL || y == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < VECTOR_SIZE; i++) {
        x[i] = (double)i;
        y[i] = (double)(VECTOR_SIZE - i);
    }

    printf("========================================\n");
    printf("Single-thread DAXPY Benchmark\n");
    printf("========================================\n");
    printf("Vector size: %d elements\n", VECTOR_SIZE);
    printf("Scalar value (a): %.2f\n", a);
    printf("----------------------------------------\n");

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < VECTOR_SIZE; i++) {
        y[i] = a * x[i] + y[i];
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double time_taken = (end.tv_sec - start.tv_sec) +
                        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Execution time: %.6f seconds\n", time_taken);
    printf("----------------------------------------\n");

    printf("Verification (first 5 elements):\n");
    for (int i = 0; i < 5; i++) {
        printf("y[%d] = %.2f (expected: %.2f)\n",
               i, y[i], a * (double)i + (double)(VECTOR_SIZE - i));
    }

    printf("\nVerification (last 5 elements):\n");
    for (int i = VECTOR_SIZE - 5; i < VECTOR_SIZE; i++) {
        printf("y[%d] = %.2f (expected: %.2f)\n",
               i, y[i], a * (double)i + (double)(VECTOR_SIZE - i));
    }

    printf("========================================\n");

    free(x);
    free(y);
    return 0;
}
