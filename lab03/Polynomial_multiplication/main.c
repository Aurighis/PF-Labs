/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed sep 30 2026*/
/*version : 1.0*/

/*Description:
 * This program performs the multiplication of two polynomials.
 */

#include <stdio.h>
#include <stdlib.h>

// This function multiplies all the elements in the input array with a
// polynomial, then it puts the answer inside of output.
void multiply(int input[], int output[], int exp, int num) {
  for (int i = 0; i < 101; i++) {            // Loop through all the elements in the input array.
    int base = input[i]; // Get the base of the number at that exponent (index).
    if (base == 0) {     // If the base is 0, skip this multiplication.
      continue;
    }
    output[i + exp] += (base * num); // Multiply the polynomials by adding the exponents and multiplying the bases.
  }
}

// This function reads the user input.
void readInput(int input[101], int exponents[201]) {
  char c; // The current character.
  int readExp = 0; // Has the program read a '^' character?
  int num = 0; // The base number.
  int exp = 0; // The exponent.
  int isNegative = 0; // Is the base negative?
  int readNum = 0; // Has the program read the base number?
  int seenX = 0; // Has the program read an x variable?
  int firstSegmentRead = 0; // Has the first part of the multiplication been read? (everything before the '*')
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
        if (isNegative) { // If the x is negative.
          if (!firstSegmentRead) { // If the first segment hasn't been read yet, subtract 1 from exponents[exp], otherwise multiply the first half of the multiplication with -x^exp.
            input[exp] -= 1;
          } else {
            multiply(input, exponents, exp, -1);
          }
        } else { // If the x is positive.
          if (!firstSegmentRead) { // If the first segment hasn't been read yet, add 1 to exponents[exp], otherwise multiply the first half of the multiplication with x^exp.
            input[exp] += 1;
          } else {
            multiply(input, exponents, exp, 1);
          }
        }
      } else { // If the number has been read.
        if (!firstSegmentRead) { // If the first segment hasn't been read yet, add num to exponents[exp], otherwise multiply the first half of the multiplication with numx^exp.
          input[exp] += num;
        } else {
          multiply(input, exponents, exp, num);
        }
      }
      if (c == ')') { // If the character was a ')', set firstSegmentRead to true.
        firstSegmentRead = 1;
      }
      exp = 0; // Reset the variables.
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
        if (!readNum) { // Assume x
          if (isNegative) { // If x is negative.
            if (!firstSegmentRead) { // If the first segment hasn't been read yet, subtract 1 from exponents[exp], otherwise multiply the first half of the multiplication with -x^exp.
              input[exp] -= 1;
            } else {
              multiply(input, exponents, exp, -1);
            }
          } else { // If x is positive.
            if (!firstSegmentRead) { // If the first segment hasn't been read yet, add 1 to exponents[exp], otherwise multiply the first half of the multiplication with x^exp.
              input[exp] += 1;
            } else {
              multiply(input, exponents, exp, 1);
            }
          }
        } else { // If there is a base.
          if (!firstSegmentRead) { // If the first segment hasn't been read yet, add num to exponents[exp], otherwise multiply the first half of the multiplication with numx^exp.
            input[exp] += num;
          } else {
            multiply(input, exponents, exp, num);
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

// This function prints the output stored in the exponents array.
void printOutput(int exponents[201]) {
  int numPrints = 0; // numPrints keeps track of how many segments have been printed.
  for (int i = 200; i >= 0; i--) { //Iterate through every exponent.
    int a = exponents[i];
    if (a == 0) { // If there are no entries for that exponent, skip over it.
      continue;
    }
    if (i > 1) { // If an exponent should be printed. (b^k where k > 1)
      if (a == 1) { // If the element == 1. (1x^3 for example)
        if (numPrints == 0) { // If it's the first print, print without a + sign, otherwise print with a + sign.
          printf("x^%d", i);
        } else {
          printf("+x^%d", i);
        }
      } else if (a == -1) { // If the element == -1 (-1x^2 for example), print with a negative sign.
        printf("-x^%d", i);
      } else {
        if (numPrints == 0 || a < 0) { // If this is the first number, or the number is negative, print without a + sign, otherwise print with a + sign.
          printf("%dx^%d", a, i);
        } else {
          printf("+%dx^%d", a, i);
        }
      }
      numPrints++; // Increase the number of prints.
    } else if (i == 1) { // If the exponent is 1. (-5x for example)
      if (a == 1) { // If the element == 1. (1x)
        if (numPrints == 0) { // If it's the first number that's being printed, don't include a + sign, otherwise include a + sign.
          printf("x");
        } else {
          printf("+x");
        }
      } else if (a == -1) { // If the element == -1 (-1x), print -x
        printf("-x");
      } else { // Otherwise check if it's the first number to be printed or if it's a negative number, then print without a + sign, otherwise print with a + sign.
        if (numPrints == 0 || a < 0) {
          printf("%dx", a);
        } else {
          printf("+%dx", a);
        }
      }
      numPrints++; // Increase the number of prints.
    } else if (i == 0) { // If there is no exponent. (5, -2, etc)
      if (numPrints == 0 || a < 0) { // If it's the first number to be printed or if it's a negative number, don't print the + sign, otherwise print the + sign.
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
  int exponents[201]; // Create an array for the exponents, the output will be written to this array.
  int input[101]; // Create an array for the user input.

  for (int i = 0; i < 201; i++) { // Populate both arrays with 0s.
    exponents[i] = 0;
    if (i < 101) {
      input[i] = 0;
    }
  }

  readInput(input, exponents); // Read the user input.
  printOutput(exponents); // Print the output.

  return 0;
}