/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri sep 18 2026*/
/*version : 1.0*/

/*Description:
 * This program determines if the input number is a Takuzu number.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  unsigned int input;
  int n1, n2, n3, result;
  n1 = -1;
  n2 = -1;
  n3 = -1;
  result = 0;
  scanf("%d", &input);
  while (input > 0) {      // While the input number is greater than 0.
    int digit = input % 2; // Get the last digit as a bit.

    n3 = n2;
    n2 = n1;
    n1 = digit; // Put the digit in n1 and shift the other two numbers up.
    if ((n3 == n2) && (n2 == n1)) { // Check if all the numbers are equal to each other (0 == 0 == 0 or 1 == 1 == 1)
      printf("NO\n"); // If this is the case, print NO, and set result to 1 so that the program doesn't print YES later.
      result = 1;
      break;
    }

    input /= 2; // Move on to the next binary digit in the number.
  }
  if (result != 1) {
    printf("YES\n"); // Print yes if the while loop concluded with no results.
  }
}