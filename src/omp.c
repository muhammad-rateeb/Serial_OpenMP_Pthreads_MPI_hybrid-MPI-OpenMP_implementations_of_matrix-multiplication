#include "matrix_utils.h"

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    Options opts;
    parse_args(argc, argv, &opts);

    if (opts.threads > 0) {
        omp_set_num_threads(opts.threads);
    }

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

    double t0 = now_seconds();
    for (int it = 0; it < opts.iters; ++it) {
        zero_matrix(c, opts.n);
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < opts.n; ++i) {
            int row = i * opts.n;
            for (int k = 0; k < opts.n; ++k) {
                double aik = a[row + k];
                int krow = k * opts.n;
                for (int j = 0; j < opts.n; ++j) {
                    c[row + j] += aik * b[krow + j];
                }
            }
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

    printf("mode=openmp n=%d iters=%d threads=%d time_s=%.6f gflops=%.3f\n",
           opts.n, opts.iters, omp_get_max_threads(), total_time, gflops);

    free(a);
    free(b);
    free(c);
    return 0;
}
