#include <stdio.h>
#include <omp.h>
int main(){
  int n=0;
  #pragma omp parallel reduction(+:n)
  n += 1;
  printf("threads=%d\n", n);
  return 0;
}
