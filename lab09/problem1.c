/*file    : problem1.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon dec 7 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if an input string can be scrambled to be equal to
 * another string.
 */

#include <stdio.h>
#include <stdlib.h>

// This function checks if two strings are equal to one another.
int checkAnswer(char *input, char *testCase, int size) {
  for (int i = 0; i < size; i++) {
    if (input[i] != testCase[i]) {
      return 0;
    }
  }
  return 1;
}

// This is the recursive function that checks if a string can be scrambled to be equal to another string.
int containsString(char *input, char *testCase, int size) {
  if (size == 1) { // This is the base case, if the size is 1, the two strings are compared.
    return checkAnswer(input, testCase, 1);
  }
  size /= 2; // The size is halved on every iteration.

  if (containsString(input, testCase, size) && containsString(input + size, testCase + size, size)) { // Checks the unscrambled case.
    return 1;
  }

  if (containsString(input, testCase + size, size) && containsString(input + size, testCase, size)) { // Checks the scrambled case.
    return 1;
  }
  return 0;
}

// The main method reads the input and calls the recursive function.
int main(int argc, char *argv[]) {
  char *input = malloc(sizeof(char) * 1024); // Allocate 1024 chars to the input array as this is the biggest the input can be.
  int index = 0;
  char c;
  while ((c = getchar()) != ' ') {
    input[index] = c;
    index++;
  }
  char *testCase = malloc(sizeof(char) * index);
  for (int i = 0; i < index; i++) {
    testCase[i] = getchar();
  }

  if (containsString(input, testCase, index)) { // Call the recursive function and print the result.
    printf("YES\n");
  } else {
    printf("NO\n");
  }

  free(input);
  free(testCase);
  return 0;
}