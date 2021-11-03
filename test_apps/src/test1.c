#include <stdio.h>

__attribute__((noinline)) int  sig_add(int a, int b)
{
  return a + b;
}

__attribute__((noinline)) int  sig_sub(int a, int b)
{
  return a - b;
}

int main()
{
  int x = 1<<30;
  int y = 1<<30;
  int z = 1<<31;
  int m = -x;
  int n = y;
  int t1 = sig_add(x, y);
  int t2 = sig_sub(m, n);
  printf("%d, %d, %d, %d, %d, %d, %d\n", x, y, z, m, n, t1, t2);

  return 0;
}