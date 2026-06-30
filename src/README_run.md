# Run Notes (WSL)

```
./build/serial -n 128 -i 1
./build/openmp -n 128 -i 1 -t 4 -v
./build/pthreads -n 128 -i 1 -t 4 -v
mpirun -np 4 ./build/mpi -n 128 -i 1 -v
mpirun -np 2 ./build/mpi_openmp -n 128 -i 1 -t 4 -v
```
