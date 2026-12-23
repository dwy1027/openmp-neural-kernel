Build completed with no compiler warnings:

```sh
gcc -Wall -Wextra -O2 -fopenmp main.c -o demo
```

One execution on this machine (exit code 0):

```text
Serial and OpenMP results match
Serial:  0.070771 s (10000 repetitions)
OpenMP:  0.051770 s (10000 repetitions, 4 threads)
Speedup: 1.37x
```

Two later runs on the same machine also matched and exited 0. Their timings were:

```text
Serial:  0.066455 s (10000 repetitions)
OpenMP:  0.056783 s (10000 repetitions, 4 threads)
Speedup: 1.17x
```

```text
Serial:  0.065538 s (10000 repetitions)
OpenMP:  0.055864 s (10000 repetitions, 4 threads)
Speedup: 1.17x
```

These times are from one environment and will differ on other machines. They are a local check, not a published benchmark.
