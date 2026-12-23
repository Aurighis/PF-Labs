/*file    : problem4.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed dec 9 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if a string of brackets is well formed or not.
 */

#include <stdio.h>

// This is a helper function that returns true if the bracket is forward facing.
int isForwards(char c) { return (c == '(' || c == '{' || c == '['); }

// This is the recursive function that determines if a string of brackets is well formed or not.
int isValid(char closing, char current, int firstCall) {
  printf("%c %c %d\n", closing, current, firstCall);
  if ((closing == '(' && current == ')') || (closing == '{' && current == '}') || (closing == '[' && current == ']')) { // If the closing bracket and the current bracket match.
    if (firstCall) { // If it's the outermost bracket, check if the string is finished, otherwise recurse.
      char a = getchar();
      if (a == '\n') {
        return 1;
      }
      char b = getchar();
      return isValid(a, b, 1);
    } // Otherwise just return true.
    return 1;
  }
  if (isForwards(current)) { // If the current bracket is forward facing and it's not a pair.
    char a = getchar();
    if (isValid(current, a, 0)) { // Recurse by getting the next bracket and comparing it to the last.
      char b = getchar();
      return isValid(closing, b, firstCall);
    }
  }
  return 0;
}

int main(int argc, char *argv[]) {
  char a = getchar();
  char b = getchar(); // Get the first two characters and call the recursive function.
  int result = isValid(a, b, 1);
  if (result) { // Print the result.
    printf("YES\n");
  } else {
    printf("NO\n");
  }
  return 0;
}