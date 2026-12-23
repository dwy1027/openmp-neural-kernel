# openmp-neural-kernel

C demonstration of a dense-layer matrix-vector kernel. The program computes the same 128×128 kernel with a serial loop and with OpenMP, checks that the two results match, and prints elapsed time for each version.

This is a small inference kernel. It does not train a neural network.

## Requirements

- GCC with OpenMP support (`-fopenmp`)

## Build and run

```sh
gcc -Wall -Wextra -O2 -fopenmp main.c -o demo
./demo
```

The program prints a match confirmation, then serial time, OpenMP time, and speedup. Timing depends on the machine and is not a published benchmark.

## Status

The correctness check and timing comparison are implemented. The kernel size is fixed at compile time (`N = 128`). There is no training loop, dataset loader, or multi-layer network.

## Provenance

Inspired by UAB CAP OpenMP neural-network coursework. The code in this repository is a small original exercise; no peer archive code is included.
