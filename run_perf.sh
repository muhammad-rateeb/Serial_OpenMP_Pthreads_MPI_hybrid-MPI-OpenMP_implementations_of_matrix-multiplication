#!/bin/bash
set -e

N=${1:-512}
ITERS=${2:-3}
THREADS=${3:-8}
RANKS=${4:-4}

./build/serial -n $N -i $ITERS
./build/openmp -n $N -i $ITERS -t $THREADS
./build/pthreads -n $N -i $ITERS -t $THREADS
mpirun -np $RANKS ./build/mpi -n $N -i $ITERS
mpirun -np 2 ./build/mpi_openmp -n $N -i $ITERS -t $THREADS
