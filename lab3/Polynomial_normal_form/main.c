/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed sep 30 2026*/
/*version : 1.1*/

/*Description:
 * This program converts the user input into the normal polynomial form.
 */

#include <stdio.h>
#include <stdlib.h>

// This function reads the user input and parses it.
void readInput(int exponents[101]) {
  char c; // The current character.
  int readExp = 0; // Has the program read a '^' character?
  int num = 0; // The base number.
  int exp = 0; // The exponent.
  int isNegative = 0; // Is the base negative?
  int readNum = 0; // Has the program read the base number?
  int seenX = 0; // Has the program read an x variable?

  while (scanf("%c", &c) == 1) { // Loop through every character in the input.
    if (c == '+') { // If the character is a +, the program should parse the previous segment of the polynomial.
      if (isNegative) { // If the base number should be negative, convert it to a negative number.
        num *= -1;
      }
      if (seenX && !readExp) { // If lets say "5x", there is no exponent so set the exponent to 1.
        exp = 1;
      }
      if (!readNum) { // If no number has been read, we can assume that this segment starts with 'x'.
        if (isNegative) { // If the x is negative subtract 1 from exponents[exp], otherwise add 1 to exponents[exp].
          exponents[exp] -= 1;
        } else {
          exponents[exp] += 1;
        }
      } else {
        exponents[exp] += num; // If the number has been read, just add the number to exponents[exp].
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
        if (!readNum) { // Assume x
          if (isNegative) { // If x is negative (-x), subtract 1 from exp, otherwise add 1 to exp.
            exponents[exp] -= 1;
          } else {
            exponents[exp] += 1;
          }
        } else {
          exponents[exp] += num;
        }
        exp = 0; //Reset all the variables.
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
  } // After the loop is over, the program should still parse one final time.

  if (isNegative) { // If the number should be negative, convert it to a negative number.
    num *= -1;
  }
  if (!readExp && seenX) { // If there is only an x without an exponent, set  the exponent to 1.
    exp = 1;
    if (!readNum) { // If the input is only an x without a base.
      if (isNegative) { // If the x is negative (-x), subtract 1 from the exponent 1, otherwise add 1 to the exponent 1.
        exponents[1] -= 1;
      } else {
        exponents[1] += 1;
      }
    } else { // If the input does have a base, add the base to the exponent 1.
      exponents[1] += num;
    }
  } else {
    if (!readNum) { // If there is no base, (x^4 for example)
      if (isNegative) { // If x is negative, subtract 1 from the exponent, otherwise add 1 to the exponent.
        exponents[exp] -= 1;
      } else {
        exponents[exp] += 1;
      }
    } else {
      exponents[exp] += num; // If there is a base, add the base to the exponent.
    }
  }
}

// This function prints the output stored in the exponents array.
void printOutput(int exponents[101]) {
  int numPrints = 0; // numPrints keeps track of how many segments have been printed.
  for (int i = 100; i >= 0; i--) { //Iterate through every exponent.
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
  int exponents[101]; // This array is structured in a way so that b = exponents[i] and k = i.

  for (int i = 0; i < 101; i++) { // Initialise the entire array to 0.
    exponents[i] = 0;
  }
  readInput(exponents); // Reads the user input.
  printOutput(exponents); // Prints the output.
  return 0;
}