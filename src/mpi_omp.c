#include "matrix_utils.h"

#include <mpi.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

static void matmul_block_omp(const double* a, const double* b, double* c, int rows, int n) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < rows; ++i) {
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

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0;
    int size = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    Options opts;
    if (rank == 0) {
        parse_args(argc, argv, &opts);
    }

    MPI_Bcast(&opts, sizeof(Options), MPI_BYTE, 0, MPI_COMM_WORLD);

    if (opts.threads > 0) {
        omp_set_num_threads(opts.threads);
    }

    int n = opts.n;
    int rows_per = n / size;
    int rem = n % size;
    int local_rows = rows_per + (rank < rem ? 1 : 0);

    int* sendcounts = NULL;
    int* displs = NULL;
    if (rank == 0) {
        sendcounts = (int*)malloc(sizeof(int) * size);
        displs = (int*)malloc(sizeof(int) * size);
        int offset = 0;
        for (int r = 0; r < size; ++r) {
            int rows = rows_per + (r < rem ? 1 : 0);
            sendcounts[r] = rows * n;
            displs[r] = offset;
            offset += rows * n;
        }
    }

    double* a = NULL;
    double* b = (double*)malloc(sizeof(double) * (size_t)n * (size_t)n);
    double* c = NULL;

    if (rank == 0) {
        a = (double*)malloc(sizeof(double) * (size_t)n * (size_t)n);
        c = (double*)malloc(sizeof(double) * (size_t)n * (size_t)n);
        if (!a || !c) {
            fprintf(stderr, "Allocation failed\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        fill_matrix(a, n, opts.seed);
        fill_matrix(b, n, opts.seed + 1u);
    }

    double* local_a = (double*)malloc(sizeof(double) * (size_t)local_rows * (size_t)n);
    double* local_c = (double*)malloc(sizeof(double) * (size_t)local_rows * (size_t)n);
    if (!local_a || !local_c || !b) {
        fprintf(stderr, "Allocation failed\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    MPI_Bcast(b, n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double total_time = 0.0;
    for (int it = 0; it < opts.iters; ++it) {
        MPI_Scatterv(a, sendcounts, displs, MPI_DOUBLE,
                     local_a, local_rows * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
        zero_matrix_block(local_c, local_rows, n);

        MPI_Barrier(MPI_COMM_WORLD);
        double t0 = MPI_Wtime();
        matmul_block_omp(local_a, b, local_c, local_rows, n);
        MPI_Barrier(MPI_COMM_WORLD);
        double t1 = MPI_Wtime();

        MPI_Gatherv(local_c, local_rows * n, MPI_DOUBLE,
                    c, sendcounts, displs, MPI_DOUBLE, 0, MPI_COMM_WORLD);

        double iter_time = t1 - t0;
        double max_time = 0.0;
        MPI_Reduce(&iter_time, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
        if (rank == 0) {
            total_time += max_time;
        }
    }

    if (rank == 0) {
        double gflops = (2.0 * n * n * n * opts.iters) / (total_time * 1e9);
        printf("mode=mpi_openmp n=%d iters=%d ranks=%d threads=%d time_s=%.6f gflops=%.3f\n",
               n, opts.iters, size, omp_get_max_threads(), total_time, gflops);

        if (opts.verify) {
            double* cref = (double*)malloc(sizeof(double) * (size_t)n * (size_t)n);
            if (!cref) {
                fprintf(stderr, "Allocation failed\n");
                MPI_Abort(MPI_COMM_WORLD, 1);
            }
            zero_matrix(cref, n);
            matmul_serial(a, b, cref, n);
            double diff = max_abs_diff(c, cref, n);
            printf("verify max_abs_diff=%.6e\n", diff);
            free(cref);
        }
    }

    free(local_a);
    free(local_c);
    free(b);
    if (rank == 0) {
        free(a);
        free(c);
        free(sendcounts);
        free(displs);
    }

    MPI_Finalize();
    return 0;
}
