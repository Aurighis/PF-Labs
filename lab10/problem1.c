/*file    : problem1.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon dec 14 2026*/
/*version : 1.0*/

/*Description:
 * This program parses a boolean formula in CNF form and then evaluates whether it is viable or not.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int amountVars = 1;

// Clause struct defines what a clause looks like.
typedef struct Clause {
  char *chars;
  int length;
} Clause;

// Helper function to check if a char is uppercase.
int isUpperCase(char c) {
  if (c >= 'A' && c <= 'Z') {
    return 1;
  }
  return 0;
}

// Function that parses the next clause which is being read in and then returns it.
Clause parseNextClause() {
  Clause c;
  c.length = 0;
  char *chars = malloc(sizeof(char) * 52);
  char current;
  while ((current = getchar()) != '&') {
    if (current == '\n') {
      break;
    }
    if (current == '(' || current == '|' || current == ')') {
      continue;
    }
    if (current == '~') { // If the variable is negated, represent it as an uppercase letter.
      char letter = getchar();
      chars[c.length] = (letter - 32);
      c.length++;
      if (letter - 96 > amountVars) {
        amountVars = letter - 96;
      }
    } else {
      chars[c.length] = current;
      c.length++;
      if (current - 96 > amountVars) {
        amountVars = current - 96;
      }
    }
  }
  c.chars = chars;
  return c;
}

// Helper function to print the solution.
void printSolution(int *possible) {
  putchar('[');
  for (int i = 0; i < amountVars - 1; i++) {
    if (possible[i] == 1) {
      printf("%c,", 'a' + i);
    } else {
      printf("~%c,", 'a' + i);
    }
  }
  if (possible[amountVars - 1] == 1) {
    printf("%c]", 'a' + amountVars - 1);
  } else {
    printf("~%c]", 'a' + amountVars - 1);
  }
  putchar('\n');
}

// This function determines if a clause is feasible with a certain set of variables.
int feasible(int *possible, Clause c) {
  for (int i = 0; i < c.length; i++) {
    char current = c.chars[i];
    int uc = isUpperCase(current);
    int value = (uc ? current + 32 : current) - 'a';
    if (possible[value] == -1) {
      return 1;
    }
    if (possible[value] == (uc ? 0 : 1)) {
      return 1;
    }
  }
  return 0;
}

// The recursive function that finds out what combinations of variables, if any, satisfy the boolean formula.
int findSolution(int *possible, int index, Clause *clauses, int numClauses) {
  if (index == amountVars) { // The base case.
    printSolution(possible);
    return 1;
  }

  int found = 0;
  int oldValue = possible[index];
  possible[index] = 0;
  int i;
  for (i = 0; i < numClauses; i++) {
    if (!feasible(possible, clauses[i])) { // We try setting the next value to a 0, if this is not feasible, revert it.
      possible[index] = oldValue;
      break;
    }
  }
  if (i == numClauses) {
    found = (findSolution(possible, index + 1, clauses, numClauses) || found);
  }

  possible[index] = 1;
  for (i = 0; i < numClauses; i++) {
    if (!feasible(possible, clauses[i])) { // Then we try setting the next value to a 1, if this doesn't work, revert it.
      possible[index] = oldValue;
      break;
    }
  }
  if (i == numClauses) {
    found = (findSolution(possible, index + 1, clauses, numClauses) || found);
  }

  possible[index] = -1; // Reset the value to -1 to try changing the previous values.
  return found;
}

int main(int argc, char *argv[]) {
  int numClauses;
  scanf("%d\n", &numClauses);
  int *possible = malloc(26 * sizeof(int)); // -1 represents an unset value, 0 represents false while 1 represents true.
  Clause *clauses = malloc(numClauses * sizeof(Clause));
  Clause c;

  for (int i = 0; i < numClauses; i++) {
    c = parseNextClause();
    clauses[i] = c;
  }

  for (int i = 0; i < amountVars; i++) {
    possible[i] = -1;
  }

  int index = 0;
  if (!findSolution(possible, index, clauses, numClauses)) { // Print "UNSATISFIABLE" if no solution is found.
    printf("UNSATISFIABLE\n");
  }

  for (int i = 0; i < numClauses; i++) { // Free the memory.
    free(clauses[i].chars);
  }
  free(possible);
  free(clauses);

  return 0;
}