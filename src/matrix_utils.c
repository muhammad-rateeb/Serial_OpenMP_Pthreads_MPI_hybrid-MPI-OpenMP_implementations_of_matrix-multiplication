#define _POSIX_C_SOURCE 200809L

#include "matrix_utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static unsigned int lcg_next(unsigned int x) {
    return 1664525u * x + 1013904223u;
}

double now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

void parse_args(int argc, char** argv, Options* opts) {
    opts->n = 512;
    opts->iters = 1;
    opts->threads = 0;
    opts->verify = 0;
    opts->seed = 1u;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            opts->n = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            opts->iters = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-t") == 0 && i + 1 < argc) {
            opts->threads = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-v") == 0) {
            opts->verify = 1;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            opts->seed = (unsigned int)atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("Usage: %s [-n size] [-i iters] [-t threads] [-v] [-s seed]\n", argv[0]);
            exit(0);
        }
    }

    if (opts->n <= 0) {
        fprintf(stderr, "Invalid n\n");
        exit(1);
    }
    if (opts->iters <= 0) {
        fprintf(stderr, "Invalid iters\n");
        exit(1);
    }
}

void fill_matrix(double* a, int n, unsigned int seed) {
    unsigned int x = seed;
    size_t total = (size_t)n * (size_t)n;
    for (size_t i = 0; i < total; ++i) {
        x = lcg_next(x);
        a[i] = (double)(x % 1000u) / 1000.0;
    }
}

void zero_matrix(double* c, int n) {
    size_t total = (size_t)n * (size_t)n;
    for (size_t i = 0; i < total; ++i) {
        c[i] = 0.0;
    }
}

void zero_matrix_block(double* c, int rows, int n) {
    size_t total = (size_t)rows * (size_t)n;
    for (size_t i = 0; i < total; ++i) {
        c[i] = 0.0;
    }
}

void matmul_serial(const double* a, const double* b, double* c, int n) {
    for (int i = 0; i < n; ++i) {
        int row = i * n;
        for (int k = 0; k < n; ++k) {
            double aik = a[row + k];
            int krow = k * n;
            for (int j = 0; j < n; ++j) {
                c[row + j] += aik * b[krow + j];
            }
        }
    }
}

double max_abs_diff(const double* a, const double* b, int n) {
    double maxd = 0.0;
    size_t total = (size_t)n * (size_t)n;
    for (size_t i = 0; i < total; ++i) {
        double d = a[i] - b[i];
        if (d < 0.0) {
            d = -d;
        }
        if (d > maxd) {
            maxd = d;
        }
    }
    return maxd;
}
