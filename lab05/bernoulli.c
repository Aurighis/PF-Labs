/*file    : bernoulli.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed oct 21 2026*/
/*version : 1.0*/

/*Description:
 * This program prints a part of bernoulli's triangle.
 */

#include <stdio.h>
#include <stdlib.h>

// Function to get the amount of digits in a number.
int getNumSize(int num) {
  if (num == 0) {
    num++;
  }
  int count = 0;
  while (num != 0) {
    num /= 10;
    count++;
  }
  return count;
}
 
// Function to print one number in the triangle.
void printNum(int **triangle, int i, int j, int length) {
  int num = triangle[i][j];        // Get the number.
  int numLength = getNumSize(num); // Get the length of the number.
  while (numLength != length) { // While the numLength isn't equal to the maximum length, keep printing '#' and increase numLength by 1.
    printf("#");
    numLength++;
  }
  if (i != j) { // Check if it's the last number in the layer of the triangle, if it is, don't print a space, otherwise print a space.
    printf("%d ", num);
  } else {
    printf("%d", num);
  }
}

int main(int argc, char *argv[]) {
  int a, b, m;
  scanf("%d %d %d", &a, &b, &m); // Read in the bounds of the pyramid and the mod.

  int **triangle = malloc((b + 1) * sizeof(int *)); // Represent the pyramid as a double array.

  for (int i = 0; i <= b; i++) {
    triangle[i] = malloc((i + 1) * sizeof(int)); // Allocate i+1 to the current index in the height of the pyramid, that way we minimise the amount of memory used.
  }

  triangle[0][0] = 1; // Set the first index to 1.
  for (int i = 1; i <= b; i++) { // Compute the rest of the pyramid up until and including the level at height b.
    triangle[i][0] = 1; // Set the first element in the current layer to 1.
    for (int j = 1; j < i; j++) {
      triangle[i][j] = (triangle[i - 1][j - 1] + triangle[i - 1][j]) % m; // Compute all the values in the current layer by looking at the layer above it.
    }
    triangle[i][i] = (triangle[i][i - 1] + 1) % m; // The last element of the layer is just the one right before it + 1.
  }

  int length = getNumSize(m - 1); // Get the maximum length that any number in the pyramid can be.

  for (int i = a - 1; i < b; i++) { // Loop over every index in the pyramid and print that number.
    for (int j = 0; j <= i; j++) {
      printNum(triangle, i, j, length);
    }
    putchar('\n');
  }

  for (int i = 0; i <= b; i++) { // Free the memory :3
    free(triangle[i]);
  }

  free(triangle);
  return 0;
}