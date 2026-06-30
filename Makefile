CC=gcc
MPICC=mpicc
CFLAGS=-O2 -std=c11 -Wall -Wextra -D_POSIX_C_SOURCE=200809L
LDFLAGS=

BUILD_DIR=build
SRC_DIR=src

all: dirs serial openmp pthreads mpi mpi_openmp

dirs:
	mkdir -p $(BUILD_DIR)

serial: $(BUILD_DIR)/serial
openmp: $(BUILD_DIR)/openmp
pthreads: $(BUILD_DIR)/pthreads
mpi: $(BUILD_DIR)/mpi
mpi_openmp: $(BUILD_DIR)/mpi_openmp

$(BUILD_DIR)/serial: $(SRC_DIR)/serial.c $(SRC_DIR)/matrix_utils.c
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/openmp: $(SRC_DIR)/omp.c $(SRC_DIR)/matrix_utils.c
	$(CC) $(CFLAGS) -fopenmp $^ -o $@

$(BUILD_DIR)/pthreads: $(SRC_DIR)/pthread.c $(SRC_DIR)/matrix_utils.c
	$(CC) $(CFLAGS) $^ -pthread -o $@

$(BUILD_DIR)/mpi: $(SRC_DIR)/mpi.c $(SRC_DIR)/matrix_utils.c
	$(MPICC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/mpi_openmp: $(SRC_DIR)/mpi_omp.c $(SRC_DIR)/matrix_utils.c
	$(MPICC) $(CFLAGS) -fopenmp $^ -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all dirs serial openmp pthreads mpi mpi_openmp clean
