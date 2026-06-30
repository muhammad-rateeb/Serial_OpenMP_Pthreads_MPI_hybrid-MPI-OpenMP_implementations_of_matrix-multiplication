#include "matrix_utils.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    Options opts;
    parse_args(argc, argv, &opts);

    size_t total = (size_t)opts.n * (size_t)opts.n;
    double* a = (double*)malloc(sizeof(double) * total);
    double* b = (double*)malloc(sizeof(double) * total);
    double* c = (double*)malloc(sizeof(double) * total);
    if (!a || !b || !c) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    fill_matrix(a, opts.n, opts.seed);
    fill_matrix(b, opts.n, opts.seed + 1u);

    double t0 = now_seconds();
    for (int it = 0; it < opts.iters; ++it) {
        zero_matrix(c, opts.n);
        matmul_serial(a, b, c, opts.n);
    }
    double t1 = now_seconds();

    double total_time = t1 - t0;
    double gflops = (2.0 * opts.n * opts.n * opts.n * opts.iters) / (total_time * 1e9);

    printf("mode=serial n=%d iters=%d time_s=%.6f gflops=%.3f\n",
           opts.n, opts.iters, total_time, gflops);

    free(a);
    free(b);
    free(c);
    return 0;
}
