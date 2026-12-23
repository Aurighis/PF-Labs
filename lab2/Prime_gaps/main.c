/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue sep 22 2026*/
/*version : 1.0*/

/*Description:
 * This program determines which two prime pairs have a big enough gap while the
 * first prime is as small as possible.
 */

#include <stdio.h>
#include <stdlib.h>

int getNextPrime(int lastPrime) { // This method gets the prime number that comes after the last prime number.
  int n = lastPrime + 2;
  if (n == 4)
    return 3;
  while (1) {
    int a = 3, sq = 9;
    while (sq <= n) {
      if (n % a == 0) {
        break;
      }
      sq += 4 * a + 4;
      a += 2;
    }
    if ((n == 2) || ((n >= 2) && (n % 2) && (sq > n))) {
      return n;
    }
    n += 2;
  }

  return 0;
}

int main(int argc, char *argv[]) {
  int n, p = 2, q = 2, diff = 0;
  scanf("%d", &n);   // Get the user input.
  while (diff < n) { // While the difference is smaller than the user input.
    p = q;
    q = getNextPrime(q); // Get the next prime pair.
    diff = q - p;
  }
  printf("%d: %d %d\n", diff, p, q); // When the difference is big enough, print the difference and the primes.

  return 0;
}