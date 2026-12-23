/*file    : problem2.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Thu dec 3 2026*/
/*version : 1.0*/

/*Description:
 * This program computes a calculation in prefix form.
 */

#include <stdio.h>
#include <stdlib.h>

// This is the recursive method that either returns the number, or computes the number by calling itself recursively.
int evaluate(char code) {
  if (code >= '0' && code <= '9') { // Base case
    return code - '0';
  }
  int c1 = evaluate(getchar()); // Recursive case
  int c2 = evaluate(getchar());
  switch (code) {
  case '+':
    return c1 + c2;
  case '-':
    return c1 - c2;
  case '*':
    return c1 * c2;
  }
  return 0;
}

// The main method to get the number and print it.
int main(int argc, char *argv[]) {
  int result = evaluate(getchar());
  printf("%d\n", result);
  return 0;
}