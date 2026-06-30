# PDC Project Report

## Abstract
This project implements large matrix multiplication using multiple parallel and distributed computing techniques. A serial baseline is compared with OpenMP, Pthreads, MPI, and a hybrid MPI+OpenMP approach. Performance is measured using execution time, speedup, and efficiency. Results show clear benefits for shared-memory parallelism and identify communication overheads that affect MPI scalability on a single machine.

## Introduction
Matrix multiplication is a fundamental operation in scientific computing, graphics, and machine learning. Its high computational cost makes it a good candidate for parallel and distributed optimization. This project demonstrates how different PDC models improve performance and how their overheads impact scalability.

## Problem Statement
Implement and compare serial and parallel versions of dense matrix multiplication $C = A \times B$, and analyze performance across multiple PDC components while ensuring correctness.

## Background and Concepts
- Time complexity of dense matrix multiplication is $O(n^3)$.
- Shared memory parallelism (OpenMP, Pthreads) focuses on thread-level concurrency and synchronization.
- Distributed memory parallelism (MPI) splits data across processes and requires explicit communication.
- Hybrid MPI+OpenMP combines inter-process data distribution with intra-process threading.

## Methodology
1) Generate deterministic input matrices $A$ and $B$ using a fixed seed.
2) Execute serial and parallel implementations with identical sizes and iterations.
3) Measure execution time and compute speedup and efficiency.
4) Validate correctness by comparing results against the serial output.

## Serial Algorithm
- Row-major storage for matrices.
- Loop order: $i$ (row) -> $k$ (shared dimension) -> $j$ (column).
- Complexity: $2n^3$ floating-point operations.

## Parallel Algorithms

### OpenMP
- Parallelize the outer row loop with static scheduling.
- Each thread computes a disjoint set of rows.
- No data races because each output row is written by a single thread.

### Pthreads
- Partition rows across threads.
- Threads are created once per iteration and joined after completion.
- No shared write conflicts due to row-level partitioning.

### MPI
- Use Scatterv/Gatherv to distribute row blocks of $A$ and collect results in $C$.
- Broadcast $B$ to all ranks.
- Synchronize with MPI_Barrier and measure max rank time using MPI_Reduce.

### Hybrid MPI + OpenMP
- MPI distributes rows across processes.
- Each MPI rank uses OpenMP to parallelize its local block.

## Tools and Environment
- WSL Ubuntu 24.04
- gcc 13.3.0, OpenMP, Pthreads
- OpenMPI 4.1.6
- Build system: Makefile

## Results and Discussion
Baseline: serial time for n=512, iters=3 is 0.252466 s. See [results_table.md](results_table.md) for a clean copy and [results.csv](results.csv) for plotting.

| Mode | Threads/Ranks | Time (s) | Speedup | Efficiency |
|------|---------------|----------|---------|------------|
| OpenMP | 4 threads | 0.124653 | 2.03 | 0.51 |
| OpenMP | 8 threads | 0.104390 | 2.42 | 0.30 |
| Pthreads | 4 threads | 0.143655 | 1.76 | 0.44 |
| Pthreads | 8 threads | 0.112958 | 2.24 | 0.28 |
| MPI | 2 ranks | 0.150671 | 1.68 | 0.84 |
| MPI | 4 ranks | 0.188415 | 1.34 | 0.34 |
| MPI+OpenMP | 2 ranks x 4 threads | 0.118178 | 2.14 | 0.27 |

Discussion:
- OpenMP and Pthreads show strong shared-memory improvements.
- MPI with 4 ranks is slower than 2 ranks due to higher communication overhead and smaller local work per rank on a single machine.
- The hybrid approach performs well but is limited by MPI communication and shared-memory contention.

## Testing and Evaluation
- Correctness was verified using max absolute difference with serial output (0.0 for tested sizes).
- All implementations produced consistent outputs on small test sizes.

## Synchronization and Communication Analysis
- OpenMP: implicit barrier at end of parallel loop.
- Pthreads: synchronization via thread join; no locks needed due to row partitioning.
- MPI: broadcast of $B$ and scatter/gather of $A$ and $C$, with barriers for timing.
- Hybrid: MPI communication plus OpenMP thread synchronization inside each rank.

## Limitations
- Tests were performed on a single machine; multi-node MPI scaling was not evaluated.
- Dense matrices require significant memory for large $n$.

## Ethical and Professional Considerations
- All code is original and focused on academic evaluation.
- Resource usage was controlled by limiting matrix sizes and iterations.
- Results are reported transparently with observed overheads.

## Conclusion
The project demonstrates how parallel and distributed techniques improve performance for compute-intensive matrix multiplication. OpenMP and Pthreads provide strong speedups on shared memory, while MPI highlights the impact of communication overhead. The hybrid approach combines both models and offers a balanced perspective on multi-level parallelism.

## References
- OpenMP API Specification
- MPI Standard
- Course notes on Parallel and Distributed Computing
