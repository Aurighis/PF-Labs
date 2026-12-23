/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue sep 22 2026*/
/*version : 1.0*/

/*Description:
 * This program calculates the number of collisions that are necessary to occur
 * until two integers are equal to one another.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int M, p, q, resultFound = 0;
  scanf("%d %d %d", &M, &p, &q); // Get the user input
  for (int i = 0; i < 10000; i++) { // M can max be 10000, so iterate over it for 10000 times.
    if (p == q) { // If p = q, break out of the loop and print the result.
      resultFound = 1;
      printf("%d: p=q=%d\n", i, p);
      break;
    }
    p = (p * 2 + 1) % M; // Otherwise, apply the equations to p and q.
    q = (q * 3 + 1) % M;
  }
  if (resultFound == 0) { // If after 10000 iterations there hasn't been a solution, print it.
    printf("No collision\n");
  }
  return 0;
}