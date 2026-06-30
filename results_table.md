# Results Table (n=512, iters=3)

Baseline serial time: 0.252466 s

| Mode | Workers | Time (s) | Speedup | Efficiency |
|------|---------|----------|---------|------------|
| Serial | 1 | 0.252466 | 1.00 | 1.00 |
| OpenMP | 4 threads | 0.124653 | 2.03 | 0.51 |
| OpenMP | 8 threads | 0.104390 | 2.42 | 0.30 |
| Pthreads | 4 threads | 0.143655 | 1.76 | 0.44 |
| Pthreads | 8 threads | 0.112958 | 2.24 | 0.28 |
| MPI | 2 ranks | 0.150671 | 1.68 | 0.84 |
| MPI | 4 ranks | 0.188415 | 1.34 | 0.34 |
| MPI+OpenMP | 2 ranks x 4 threads | 0.118178 | 2.14 | 0.27 |
