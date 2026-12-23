/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Thu oct 1 2026*/
/*version : 1.0*/

/*Description:
 * This program performs a polynomial division by storing the values per exponents in arrays and then performing a polynomial division on those arrays.
 */

#include <stdio.h>
#include <stdlib.h>

// This method gets the length of an array by counting in reverse if the current index is not 0.
int getLength(int arr[]) {
  for (int i = 100; i >= 0; i--) {
    if (arr[i] != 0) {
      return i;
    }
  }
  return 0;
}

// This method performs the polynomial division.
int divide(int input[], int divisors[], int output[]) {
  int inputLength = getLength(input); // Get the length of the numerator and the divisor.
  int divisorsLength = getLength(divisors);
  int highestInput = input[inputLength]; // Get the number with the largest exponent for both the numerator and the divisor.
  int highestDivisor = divisors[divisorsLength];
  int divisible = 1; // Assume that the division wont have a remainder and that it'll be divisible.
  while (inputLength >= divisorsLength) { // While the greatest exponent in the input is greater or equal to the greatest exponent of the divisor.
    divisible = 1; // Set divisible to 1.
    if (highestDivisor == 0 || highestInput % highestDivisor != 0) { // If the bases of the greatest exponents are not divisible by one another, return 0.
      return 0;
    }
    output[inputLength - divisorsLength] = highestInput / highestDivisor; // Set the output with exponent inputLength - divisorsLength to the division of the numerator and the divisor.
    for (int i = 0; i < divisorsLength + 1; i++) {
      input[inputLength - i] -= (divisors[divisorsLength - i] * output[inputLength - divisorsLength]); // For every divisor, subtract the divisor multiplied by the last output from the input at the index of the divisor.
    }
    inputLength = getLength(input); // Recalculate the input length and the highest input.
    highestInput = input[inputLength];
    for (int i = 0; i < inputLength + 1; i++) { // If every input is equal to 0, then there's no remainder, if not, continue the while loop.
      if (input[i] != 0) {
        divisible = 0;
        break;
      }
    }
    if (divisible) { // If there's no remainder, return 1.
      return 1;
    }
  }
  return 0; // Return 0 if there's a remainder.
}

// This function is used to read the user input while populating the input and divisor arrays.
void readInput(int input[101], int divisor[101]) {
  char c; // The current character.
  int readExp = 0; // Has the program read a '^' character?
  int num = 0; // The base number.
  int exp = 0; // The exponent.
  int isNegative = 0; // Is the base negative?
  int readNum = 0; // Has the program read the base number?
  int seenX = 0; // Has the program read an x variable?
  int firstSegmentRead = 0; // Has the numerator been read?
  while (scanf("%c", &c) == 1) { // Loop through every character in the input.
    if (c == '(' || c == '*' || c == ' ') { // If the current character is a (, * or ' ', skip it.
      continue;
    }
    if (c == '+' || c == ')') { // If the character is a + or a ), the program should parse the previous segment of the polynomial.
      if (isNegative) { // If the base number should be negative, convert it to a negative number.
        num *= -1;
      }
      if (seenX && !readExp) { // If lets say "5x", there is no exponent so set the exponent to 1.
        exp = 1;
      }
      if (!readNum) { // If no number has been read, we can assume that this segment starts with 'x'.
        if (isNegative) { // If the x is negative subtract 1 from exponents[exp], otherwise add 1 to exponents[exp].
          if (!firstSegmentRead) {
            input[exp] -= 1;
          } else {
            divisor[exp] -= 1;
          }
        } else {
          if (!firstSegmentRead) {
            input[exp] += 1;
          } else {
            divisor[exp] += 1;
          }
        }
      } else { // If the number has been read.
        if (!firstSegmentRead) { // If it is a numerator, add it to input, otherwise add it to divisor.
          input[exp] += num;
        } else {
          divisor[exp] += num;
        }
      }
      if (c == ')') {
        firstSegmentRead = 1; // If the ) character has been read, the numerator has been read.
      }
      exp = 0; // Reset all the variables.
      num = 0;
      readExp = 0;
      isNegative = 0;
      seenX = 0;
      readNum = 0;
      continue;
    }
    if (c == 'x') { // If the current character = 'x', set seenX to true.
      seenX = 1;
      continue;
    }
    if (c == '-') { // If the current character = '-':
      if (readExp || seenX || readNum) { // If the program has read an exponent, has seen an X, or has read a base number, it should parse the previous segment.
        if (isNegative) { // If the base number should be negative, convert it to a negative number.
          num *= -1;
        }
        if (seenX && !readExp) { // If there is no exponent and there is an x, set the exponent to 1.
          exp = 1;
        }
        if (!readNum) { // If x
          if (isNegative) { // If x is negative. (-x)
            if (!firstSegmentRead) { // If it is a numerator, add it to input, otherwise add it to divisor.
              input[exp] -= 1;
            } else {
              divisor[exp] -= 1;
            }
          } else { // If x is positive. (x)
            if (!firstSegmentRead) { // If it is a numerator, add it to input, otherwise add it to divisor.
              input[exp] += 1;
            } else {
              divisor[exp] += 1;
            }
          }
        } else { // If there is a base.
          if (!firstSegmentRead) { // If it is a numerator, add it to input, otherwise add it to divisor.
            input[exp] += num;
          } else {
            divisor[exp] += num;
          }
        }
        exp = 0; // Reset all the variables.
        num = 0;
        readExp = 0;
        seenX = 0;
        readNum = 0;
      }
      isNegative = 1; // Set negative to true.
      continue;
    }
    if (c == '^') { // If the current character = '^', set readExp to true.
      readExp = 1;
      continue;
    }
    if (c >= '0' && c <= '9') { // If the current character is a number.
      if (readExp) { // If readExp is true, then the number is an exponent, otherwise it's the base.
        exp *= 10;
        exp += c - '0';
      } else {
        readNum = 1;
        num *= 10;
        num += c - '0';
      }
    }
  }
}

// This function prints the output.
void printOutput(int exponents[101]) {
  int numPrints = 0; // numPrints keeps track of how many segments have been printed.
  for (int i = 100; i >= 0; i--) { // Iterate through every exponent.
    int a = exponents[i];
    if (a == 0) { // If there are no entries for that exponent, skip over it.
      continue;
    }
    if (i > 1) {    // If an exponent should be printed. (b^k where k > 1)
      if (a == 1) { // If the element == 1. (1x^3 for example)
        if (numPrints == 0) { // If it's the first print, print without a +
                              // sign, otherwise print with a + sign.
          printf("x^%d", i);
        } else {
          printf("+x^%d", i);
        }
      } else if (a == -1) { // If the element == -1 (-1x^2 for example), print
                            // with a negative sign.
        printf("-x^%d", i);
      } else {
        if (numPrints == 0 ||
            a < 0) { // If this is the first number, or the number is negative,
                     // print without a + sign, otherwise print with a + sign.
          printf("%dx^%d", a, i);
        } else {
          printf("+%dx^%d", a, i);
        }
      }
      numPrints++;       // Increase the number of prints.
    } else if (i == 1) { // If the exponent is 1. (-5x for example)
      if (a == 1) {      // If the element == 1. (1x)
        if (numPrints ==
            0) { // If it's the first number that's being printed, don't include
                 // a + sign, otherwise include a + sign.
          printf("x");
        } else {
          printf("+x");
        }
      } else if (a == -1) { // If the element == -1 (-1x), print -x
        printf("-x");
      } else { // Otherwise check if it's the first number to be printed or if
               // it's a negative number, then print without a + sign, otherwise
               // print with a + sign.
        if (numPrints == 0 || a < 0) {
          printf("%dx", a);
        } else {
          printf("+%dx", a);
        }
      }
      numPrints++;       // Increase the number of prints.
    } else if (i == 0) { // If there is no exponent. (5, -2, etc)
      if (numPrints == 0 ||
          a < 0) { // If it's the first number to be printed or if it's a
                   // negative number, don't print the + sign, otherwise print
                   // the + sign.
        printf("%d", a);
      } else {
        printf("+%d", a);
      }
      numPrints++; // Increase the number of prints.
    }
  }
  if (numPrints == 0) { // If nothing has been printed, print 0.
    printf("0");
  }
  putchar('\n'); // Print a new line at the very end.
}

int main(int argc, char *argv[]) {
  int exponents[101]; // Initialise the arrays for the output, the input, and the divisors.
  int input[101];
  int divisor[101];

  for (int i = 0; i < 101; i++) { // Set them all equal to 0.
    exponents[i] = 0;
    input[i] = 0;
    divisor[i] = 0;
  }

  readInput(input, divisor); // Read the input and parse it.

  if (divide(input, divisor, exponents) == 0) { // If there is a remainder, print INDIVISIBLE, otherwise print the output.
    printf("INDIVISIBLE\n");
    return 0;
  } else {
    printOutput(exponents);
  }
  return 0;
}