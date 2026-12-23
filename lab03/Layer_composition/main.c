/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri oct 2 2026*/
/*version : 1.0*/

/*Description:
 * This program is able to output a shape by stacking multiple layers on top of
 * each other. The shape is written in the form of an array where the index is
 * the x coordinate and the element is the height.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int size = 0;
  scanf("%d", &size); // Read in the size of the array.
  int result[size];
  for (int i = 0; i < size; i++) { // Create an array of that size and populate it with 0s.
    result[i] = 0;
  }
  int x, length, height;
  while (scanf("%d %d %d", &x, &length, &height) == 3) { // While there are 3 numbers being read...
    for (int i = x; i <= length; i++) { // Loop from x up and including length and increment the result array by height.
      result[i] += height;
    }
  }
  printf("%d\n", size); // Print the size of the array.
  for (int i = 0; i < size; i++) { // For every element in the array.
    if (i == size - 1) { // If it's the last element, print it without a space and with a new line, otherwise print it with a space.
      printf("%d\n", result[i]);
    } else {
      printf("%d ", result[i]);
    }
  }
  return 0;
}