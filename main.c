#include <stdio.h>
#include <math.h>
#include <omp.h>
#define N 128
static double w[N][N],x[N],a[N],b[N];
int main(void){for(int i=0;i<N;i++){x[i]=i*.01;for(int j=0;j<N;j++)w[i][j]=(i+j)*.001;}for(int i=0;i<N;i++)for(int j=0;j<N;j++)a[i]+=w[i][j]*x[j];
#pragma omp parallel for num_threads(4)
for(int i=0;i<N;i++){double sum=0;for(int j=0;j<N;j++)sum+=w[i][j]*x[j];b[i]=sum;}
for(int i=0;i<N;i++)if(fabs(a[i]-b[i])>1e-10)return 1;puts("Serial and OpenMP results match");return 0;}
