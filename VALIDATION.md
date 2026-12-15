Build passed; execution exit code 0.

```text
main.c: In function ‘main’:
main.c:9:1: warning: this ‘for’ clause does not guard... [-Wmisleading-indentation]
    9 | for(int i=0;i<N;i++)if(fabs(a[i]-b[i])>1e-10)return 1;puts("Serial and OpenMP results match");return 0;}
      | ^~~
main.c:9:55: note: ...this statement, but the latter is misleadingly indented as if it were guarded by the ‘for’
    9 | for(int i=0;i<N;i++)if(fabs(a[i]-b[i])>1e-10)return 1;puts("Serial and OpenMP results match");return 0;}
      |                                                       ^~~~
Serial and OpenMP results match

```
