#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define VECTOR_SIZE 1000000
#ifndef NUM_THREADS
#define NUM_THREADS 8
#endif

typedef struct {
    int thread_id;
    int start_idx;
    int end_idx;
    double *x;
    double *y;
    double a;
} thread_data_t;

// Thread function for daxpy operation
void* daxpy_thread(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    
    // Perform daxpy: y = a*x + y
    for (int i = data->start_idx; i < data->end_idx; i++) {
        data->y[i] = data->a * data->x[i] + data->y[i];
    }
    
    return NULL;
}

int main() {
    double *x, *y;
    double a = 2.5;
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    
    // Allocate memory
    x = (double*)malloc(VECTOR_SIZE * sizeof(double));
    y = (double*)malloc(VECTOR_SIZE * sizeof(double));
    
    if (x == NULL || y == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    // Initialize vectors
    for (int i = 0; i < VECTOR_SIZE; i++) {
        x[i] = (double)i;
        y[i] = (double)(VECTOR_SIZE - i);
    }
    
    printf("===========================================\n");
    printf("Multi-threaded DAXPY Benchmark\n");
    printf("===========================================\n");
    printf("Number of threads: %d\n", NUM_THREADS);
    printf("Vector size: %d elements\n", VECTOR_SIZE);
    printf("Scalar value (a): %.2f\n", a);
    printf("-------------------------------------------\n");
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    // Create threads
    int chunk_size = VECTOR_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_idx = i * chunk_size;
        thread_data[i].end_idx = (i == NUM_THREADS - 1) ? VECTOR_SIZE : (i + 1) * chunk_size;
        thread_data[i].x = x;
        thread_data[i].y = y;
        thread_data[i].a = a;
        
        if (pthread_create(&threads[i], NULL, daxpy_thread, &thread_data[i]) != 0) {
            fprintf(stderr, "Failed to create thread %d\n", i);
            return 1;
        }
    }
    
    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("Execution time: %.6f seconds\n", time_taken);
    printf("-------------------------------------------\n");
    
    // Verify result (first and last few elements)
    printf("Verification (first 5 elements):\n");
    for (int i = 0; i < 5; i++) {
        printf("  y[%d] = %.2f (expected: %.2f)\n", 
               i, y[i], a * (double)i + (double)(VECTOR_SIZE - i));
    }
    
    printf("\nVerification (last 5 elements):\n");
    for (int i = VECTOR_SIZE - 5; i < VECTOR_SIZE; i++) {
        printf("  y[%d] = %.2f (expected: %.2f)\n", 
               i, y[i], a * (double)i + (double)(VECTOR_SIZE - i));
    }
    printf("===========================================\n");
    
    free(x);
    free(y);
    
    return 0;
}
