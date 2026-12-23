#include <stdio.h>
#include <math.h>
#include <omp.h>

#define N 128
#define REPS 10000
#define THREADS 4

static double w[N][N], x[N], a[N], b[N];

static void init_inputs(void)
{
    for (int i = 0; i < N; i++) {
        x[i] = i * 0.01;
        for (int j = 0; j < N; j++) {
            w[i][j] = (i + j) * 0.001;
        }
    }
}

static void serial_kernel(void)
{
    for (int i = 0; i < N; i++) {
        double sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += w[i][j] * x[j];
        }
        a[i] = sum;
    }
}

static void openmp_kernel(void)
{
#pragma omp parallel for num_threads(THREADS)
    for (int i = 0; i < N; i++) {
        double sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += w[i][j] * x[j];
        }
        b[i] = sum;
    }
}

static int results_match(void)
{
    for (int i = 0; i < N; i++) {
        if (fabs(a[i] - b[i]) > 1e-10) {
            fprintf(stderr, "Mismatch at index %d: serial=%g openmp=%g\n",
                    i, a[i], b[i]);
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    init_inputs();
    serial_kernel();
    openmp_kernel();

    if (!results_match()) {
        return 1;
    }
    puts("Serial and OpenMP results match");

    for (int r = 0; r < 100; r++) {
        serial_kernel();
        openmp_kernel();
    }

    double t0 = omp_get_wtime();
    for (int r = 0; r < REPS; r++) {
        serial_kernel();
    }
    double serial_s = omp_get_wtime() - t0;

    t0 = omp_get_wtime();
    for (int r = 0; r < REPS; r++) {
        openmp_kernel();
    }
    double openmp_s = omp_get_wtime() - t0;

    printf("Serial:  %.6f s (%d repetitions)\n", serial_s, REPS);
    printf("OpenMP:  %.6f s (%d repetitions, %d threads)\n",
           openmp_s, REPS, THREADS);
    if (openmp_s > 0.0) {
        printf("Speedup: %.2fx\n", serial_s / openmp_s);
    }

    return 0;
}
