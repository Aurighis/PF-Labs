/*file    : problem3.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue dec 8 2026*/
/*version : 1.0*/

/*Description:
 * This program eliminates either the leftmost or rightmost element in an array
 * to end up with the biggest possible number.
 */

#include <stdio.h>
#include <stdlib.h>

// This is the recursive function that finds the biggest possible number.
int findHighestScore(int *input, int size, int originalSize, int leftIndex, int rightIndex, int **cache) {
  if (size == 1) { // The base case, if size == 1 (or leftIndex == rightIndex), return the last number left in the array.
    return input[leftIndex];
  }

  if (cache[leftIndex][rightIndex] != -1) { // I use a cache (memoisation) to lookup numbers that have previously been calculated.
    return cache[leftIndex][rightIndex];
  }

  int res1, res2; // If the number doesn't exist in the cache yet, it has to be calculated.
  res1 = size * input[leftIndex] + findHighestScore(input, size - 1, originalSize, leftIndex + 1, rightIndex, cache);
  res2 = size * input[rightIndex] + findHighestScore(input, size - 1, originalSize, leftIndex, rightIndex - 1, cache);
  if (res1 > res2) { // Add the bigger number to the cache and return it.
    cache[leftIndex][rightIndex] = res1;
  } else {
    cache[leftIndex][rightIndex] = res2;
  }
  return cache[leftIndex][rightIndex];
}

int main(int argc, char *argv[]) {
  int size; // Read in the inputs and create the cache.
  scanf("%d", &size);
  int *input = malloc(sizeof(int) * size);
  for (int i = 0; i < size; i++) {
    scanf("%d", &input[i]);
  }
  int **cache = malloc(size * sizeof(int *));
  for (int i = 0; i < size; i++) {
    cache[i] = malloc(size * sizeof(int));
    for (int j = 0; j < size; j++) {
      cache[i][j] = -1;
    }
  }

  int highestScore = findHighestScore(input, size, size, 0, size - 1, cache); // Find the highest possible score recursively.
  printf("%d\n", highestScore);

  free(input); // Free all the memory.
  for (int i = 0; i < size; i++) {
    free(cache[i]);
  }
  free(cache);
  return 0;
}