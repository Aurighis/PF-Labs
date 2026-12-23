/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri oct 2 2026*/
/*version : 1.1*/

/*Description:
 * This program prints the different layers that make up a shape. It does this
 * by searching for the tallest peak in the shape and then continously removing
 * that peak until nothing is left.
 */

#include <stdio.h>
#include <stdlib.h>

// This function gets the index of the peak in the array.
int getPeakIndex(int *input, int length) {
  int peakIndex = 0; // Assume that the index of the tallest peak is 0.
  for (int i = 0; i < length; i++) { // Loop through the entire array.
    if (input[i] > input[peakIndex]) { // If there is an element with a height greater than the element at the peakIndex, let peakIndex be equal to that element.
      peakIndex = i;
    }
  }
  return peakIndex; // Return peakIndex.
}

int main(int argc, char *argv[]) {
  int size;
  scanf("%d", &size); // Read in the size of the array.

  int *input = malloc(size * sizeof(int)); // Allocate enough memory for the array.

  for (int i = 0; i < size; i++) {
    scanf("%d", input + i); // Populate the array.
  }

  printf("%d\n", size); // Print the size of the array.

  int peakIndex = getPeakIndex(input, size); // Get the index of the peak for the array.
  int x2 = peakIndex; // x2 is the rightmost index of the peak, we initialise this to the peak index for now.
  int leftEdge = 0, rightEdge = 0; // leftEdge and rightEdge are used later to calculate the height of the peak.
  int height = 0; // The height of the peak.
  while (input[peakIndex] != 0) { // While the height of the peak is not 0, keep looping.
    while (input[x2 + 1] == input[peakIndex] && x2 + 1 != size) { // While the next index to the right is the same height as the peakIndex, increment x2.
      x2++;
    }
    if (peakIndex == 0) { // If the peak is all the way to the left, let leftEdge be equal to the height of the peak, otherwise let leftEdge be equal to the height of the peak minus the height of the element to the left of the peak.
      leftEdge = input[peakIndex];
    } else {
      leftEdge = input[peakIndex] - input[peakIndex - 1];
    }
    if (x2 + 1 == size) { // If the peak is all the way to the right, let rightEdge be equal to the height of the peak, otherwise let rightEdge be equal to the height of the peak minus the height of the element to the right of the peak.
      rightEdge = input[peakIndex];
    } else {
      rightEdge = input[x2] - input[x2 + 1];
    }
    if (leftEdge <= rightEdge) { // Set height to be equal to the smallest difference in height.
      height = leftEdge;
    } else {
      height = rightEdge;
    }
    printf("%d %d %d\n", peakIndex, x2, height); // Print the left most index, the right most index, and the height.
    for (int i = peakIndex; i <= x2; i++) { // Subtract the height of the peak from every index making up the peak.
      input[i] -= height;
    }

    leftEdge = 0; // Reset the variables.
    rightEdge = 0;
    height = 0;
    peakIndex = getPeakIndex(input, size); // Get the new highest peak.
    x2 = peakIndex;
  }
  free(input); // Free the memory used to store the input.
  return 0;
}