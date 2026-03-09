#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 1024
#define NUM_THREADS 4

double a = 2.0;
double x[N], y[N];

typedef struct { int start; int end; } ThreadArgs;

void* daxpy(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    for (int i = args->start; i < args->end; i++) {
        y[i] = a * x[i] + y[i];
    }
    return NULL;
}

int main() {
    for (int i = 0; i < N; i++) { x[i] = i; y[i] = i * 0.5; }
    pthread_t threads[NUM_THREADS];
    ThreadArgs args[NUM_THREADS];
    int chunk = N / NUM_THREADS;
    for (int t = 0; t < NUM_THREADS; t++) {
        args[t].start = t * chunk;
        args[t].end = (t + 1) * chunk;
        pthread_create(&threads[t], NULL, daxpy, &args[t]);
    }
    for (int t = 0; t < NUM_THREADS; t++) pthread_join(threads[t], NULL);
    printf("y[0]=%.2f y[N-1]=%.2f\n", y[0], y[N-1]);
    return 0;
}
