#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

#include <stddef.h>

typedef struct Options {
    int n;
    int iters;
    int threads;
    int verify;
    unsigned int seed;
} Options;

double now_seconds(void);
void parse_args(int argc, char** argv, Options* opts);

void fill_matrix(double* a, int n, unsigned int seed);
void zero_matrix(double* c, int n);
void zero_matrix_block(double* c, int rows, int n);
void matmul_serial(const double* a, const double* b, double* c, int n);

double max_abs_diff(const double* a, const double* b, int n);

#endif
