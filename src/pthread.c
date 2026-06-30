#include "matrix_utils.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct ThreadArgs {
    const double* a;
    const double* b;
    double* c;
    int n;
    int row_start;
    int row_end;
} ThreadArgs;

static void* worker(void* arg) {
    ThreadArgs* t = (ThreadArgs*)arg;
    for (int i = t->row_start; i < t->row_end; ++i) {
        int row = i * t->n;
        for (int k = 0; k < t->n; ++k) {
            double aik = t->a[row + k];
            int krow = k * t->n;
            for (int j = 0; j < t->n; ++j) {
                t->c[row + j] += aik * t->b[krow + j];
            }
        }
    }
    return NULL;
}

int main(int argc, char** argv) {
    Options opts;
    parse_args(argc, argv, &opts);

    int threads = opts.threads > 0 ? opts.threads : 4;

    size_t total = (size_t)opts.n * (size_t)opts.n;
    double* a = (double*)malloc(sizeof(double) * total);
    double* b = (double*)malloc(sizeof(double) * total);
    double* c = (double*)malloc(sizeof(double) * total);
    double* cref = NULL;

    if (!a || !b || !c) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    fill_matrix(a, opts.n, opts.seed);
    fill_matrix(b, opts.n, opts.seed + 1u);

    pthread_t* tids = (pthread_t*)malloc(sizeof(pthread_t) * threads);
    ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs) * threads);
    if (!tids || !args) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    double t0 = now_seconds();
    for (int it = 0; it < opts.iters; ++it) {
        zero_matrix(c, opts.n);
        int rows_per = opts.n / threads;
        int rem = opts.n % threads;
        int start = 0;
        for (int t = 0; t < threads; ++t) {
            int extra = t < rem ? 1 : 0;
            int end = start + rows_per + extra;
            args[t].a = a;
            args[t].b = b;
            args[t].c = c;
            args[t].n = opts.n;
            args[t].row_start = start;
            args[t].row_end = end;
            pthread_create(&tids[t], NULL, worker, &args[t]);
            start = end;
        }
        for (int t = 0; t < threads; ++t) {
            pthread_join(tids[t], NULL);
        }
    }
    double t1 = now_seconds();

    if (opts.verify) {
        cref = (double*)malloc(sizeof(double) * total);
        if (!cref) {
            fprintf(stderr, "Allocation failed\n");
            return 1;
        }
        zero_matrix(cref, opts.n);
        matmul_serial(a, b, cref, opts.n);
        double diff = max_abs_diff(c, cref, opts.n);
        printf("verify max_abs_diff=%.6e\n", diff);
        free(cref);
    }

    double total_time = t1 - t0;
    double gflops = (2.0 * opts.n * opts.n * opts.n * opts.iters) / (total_time * 1e9);

    printf("mode=pthreads n=%d iters=%d threads=%d time_s=%.6f gflops=%.3f\n",
           opts.n, opts.iters, threads, total_time, gflops);

    free(tids);
    free(args);
    free(a);
    free(b);
    free(c);
    return 0;
}
