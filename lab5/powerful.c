/*file    : powerful.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed oct 21 2026*/
/*version : 1.0*/

/*Description:
 * This program can print the result of 2^n in scientific notation.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int n;
  int exp = 1;
  int negExp;
  int isNeg = 0;
  scanf("%d", &n); // Read in n.

  int *digitArray = malloc(10000 * sizeof(int)); // Allocate memory for an array of integers which is 10000 units long.
  digitArray[0] = 1; // Set the first index = 1.

  if (n > 0) { // If n is positive:
    for (int i = 0; i < n; i++) { // Loop through every number 0 to n.
      for (int j = exp - 1; j >= 0; j--) { // Loop through the digits array backwards.
        digitArray[j] *= 2; // Multiply the current digit with 2.
        if (digitArray[j] >= 10) { // If the number at the current index went over 10:
          exp++; // Add 1 to exp (this increases the digitsArray by 1)
          digitArray[j + 1] += 1; // Add the rest to the next element in the array.
          digitArray[j] -= 10; // Subtract 10 from the current element to make it a single digit again.
        }
        if (digitArray[exp - 1] == 0) { // Only increase the length of the array if the last element got populated.
          exp--;
        }
      }
    }
  } else if (n < 0) { // If n is negative:
    isNeg = 1; // Set isNeg to true.
    for (int i = 0; i > n; i--) { // Loop through every number 0 to n. 
      for (int j = exp - 1; j >= 0; j--) { // Loop through the digits array backwards.
        digitArray[j] *= 5; // We do *= 5 as this computes the result for when the exponent is negative.
        if (digitArray[j] >= 10) { // If the number at the current index went over 10:
          exp++; // Add 1 to exp (this increases the digitsArray by 1)
          digitArray[j + 1] += digitArray[j] / 10; // Carry the rest over to the next element in the array.
          digitArray[j] %= 10; // Make sure the current element is only 1 digit long.
        }
        if (digitArray[exp - 1] == 0) { // Only increase the length of the array if the last element got populated.
          exp--;
        }
      }
    }
  } else { // If n is zero, return the following:
    printf("1*10^0\n");
    return 0;
  }

  printf("%d", digitArray[exp - 1]); // Print the last number in the array.
  if (exp > 1) { // If there is another digit, print a dot.
    printf(".");
  }
  for (int i = exp - 2; i >= 0; i--) { // Print all the other digits in the array.
    printf("%d", digitArray[i]);
  }
  if (isNeg) { // If n is negative:
    negExp = -(-n - exp + 1); // First compute the negative exponent with this small formula.
    printf("*10^%d\n", negExp); // Print with the negative exponent.
  } else { // Otherwise just print *10^(exponent)
    printf("*10^%d\n", exp - 1);
  }

  return 0;
}