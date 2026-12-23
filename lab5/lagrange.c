/*file    : lagrange.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue oct 20 2026*/
/*version : 1.0*/

/*Description:
 * This program computes the 4 squares that are necessary to sum to n.
 * (Lagrange's four squares)
 */

#include <stdio.h>
#include <stdlib.h>

// Cute small function that returns n^2
int pow2(int n) {
  return n * n;
}

// Function to check if all the powers are equal the the result.
int rightAnswer(int a, int b, int c, int d, int result) {
  if (pow2(a) + pow2(b) + pow2(c) + pow2(d) == result) {
    return 1;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  int num = 0;
  scanf("%d", &num); // Read in the number that we want to compute.
  int a = 0, b = 0, c = 0, d = 0; // The 4 squares.
  int foundAnswer = 0; // Has the answer been found?

  for (int i = 1; i <= num; i++) { // Loop through all the numbers up until and including num.
    if (rightAnswer(a, b, c, d, num) || foundAnswer) { // If the current values compute the right answer, or the right answer has been found, break early.
      break;
    }
    a = i; // Set the first square = i.
    for (int j = 1; j <= num; j++) { // Loop through all the numbers up until and including num.
      if (foundAnswer || rightAnswer(a, b, c, d, num)) { // If the current values compute the right answer, or the right answer has been found, break early.
        break;
      }
      b = j; // Set the second square = j.
      if (b > a || pow2(b) > (num - pow2(a))) { // If b > a or the power of b is greater than num - the power of a, break early.
        b = 0; // Reset the second square.
        break;
      }
      if (rightAnswer(a, b, c, d, num)) { // If the right answer has been found, set foundAnswer to true and break.
        foundAnswer = 1;
        break;
      }
      for (int k = 1; k <= num; k++) { // Loop through all the numbers up until and including num.
        if (foundAnswer) { // If the answer has been found, break.
          break;
        }
        c = k; // Set the third square = k.
        if (c > b || pow2(c) > (num - pow2(b) - pow2(a))) { // If c > b or the power of c is greater than num - the power of a - the power of b, break early.
          c = 0; // Reset the third square.
          break;
        }
        if (rightAnswer(a, b, c, d, num)) { // If the right answer has been found, set foundAnswer to true and break.
          foundAnswer = 1;
          break;
        }
        for (int l = 1; l <= num; l++) { // Loop through all the numbers up until and including num.
          d = l;    // Set the fourth square = l.
          if (d > c || pow2(d) > (num - pow2(c) - pow2(b) - pow2(a))) { // If d > c or the power of d is greater than num - the power of a - the power of b - the power of c, break early.
            d = 0; // Reset the fourth square.
            break;
          }
          if (rightAnswer(a, b, c, d, num)) { // If the right answer has been found, set foundAnswer = 1 and break early.
            foundAnswer = 1;
            break;
          }
        }
      }
    }
  }

  printf("%d^2+%d^2+%d^2+%d^2\n", a, b, c, d); // When the squares have been found, print them!

  return 0;
}