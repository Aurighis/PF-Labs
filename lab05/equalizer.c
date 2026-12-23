/*file    : equalizer.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Thu oct 15 2026*/
/*version : 1.0*/

/*Description:
 * This program will equalise an array, this means that there wont be any jumps
 * in values greater than 1.
 */

#include <stdio.h>
#include <stdlib.h>

// This function prints the array
void printArray(int size, int *array) {
  printf("[%d", array[0]);
  for (int i = 1; i < size; i++) {
    printf(",%d", array[i]);
  }
  printf("]\n");
}

int main(int argc, char *argv[]) {
  int size = 0;
  scanf("%d", &size); // Read in the size of the array.
  int *array = malloc(size * sizeof(int)); // Allocate that array using malloc (because Meijster said so)
  for (int i = 0; i < size; i++) {
    scanf("%d", &array[i]); // Read in the values of the array and populate it.
  }

  // Now here comes the fun part :3
  // Start at index 0, and try looping over the entire array.
  for (int i = 0; i < size; i++) {
    if (i == 0) { // If it's the first index, just check the next index to see if the first two number should be equalised.
      if (array[i] >= array[i + 1] + 2) {
        array[i]--; // By performing these two operations on the array, we decrease the current value and increase the next value in the array.
        array[i + 1]++;
        i--; // Do i-- to see if this first index should be decreased again.
      }
    } else if (i == size - 1) { // This is very similar to the first index, just do it reversed for the last index.
      if (array[i] >= array[i - 1] + 2) {
        array[i]--;
        array[i - 1]++;
        i -= 2; // Now we do i -= 2, this is because after changing the previous value, the value before that one might have to be updated as well. By doing i -= 2, we jump 1 index backwards.
      }
    } else { // If the index is somewhere in the middle of the array:
      if (array[i + 1] == array[i - 1] &&
          array[i] >=
              array[i - 1] + 2) { // If both the values to the left and to the right are equal (and they should be equalised), equalise the left one.
        array[i]--;
        array[i - 1]++;
        i -= 2;
      } else if (array[i] >= array[i - 1] + 2 &&
                 array[i - 1] < array[i + 1]) { // Check if the value to the left should be equalised.
        array[i]--;
        array[i - 1]++;
        i -= 2;
      } else if (array[i] >= array[i + 1] + 2 &&
                 array[i - 1] > array[i + 1]) { // Check if the value to the right should be equalised.
        array[i]--;
        array[i + 1]++;
        i -= 2;
      }
    }
  }

  printArray(size, array); // Print the array!!! Good job :3

  return 0;
}