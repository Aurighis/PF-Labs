/*file    : problem5.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed dec 9 2026*/
/*version : 1.0*/

/*Description:
 * This program finds the ideal bit combination which satisfies these rules:
 * The number of 1's have to be the same as the number of 0's
 * There cannot be 3 consecutive 1's or 0's
 * Adding up all numbers where the bit is a 1 gives the result.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// This function checks if the current bitmap is a valid bitmap.
int isValid(int *bitmap, int size, int length) {
  int oneCount = 0;
  int sequence1 = 0;
  int sequence0 = 0;
  for (int i = 0; i < length; i++) {
    if (bitmap[i]) {
      oneCount++;
      sequence1++;
      sequence0 = 0;
    } else {
      sequence1 = 0;
      sequence0++;
    }
    if (sequence1 == 3 || sequence0 == 3) { // If there is a sequence of 3 1's or 3 0's, return false.
      return 0;
    }
  }
  int zeroCount = length - oneCount;
  if (oneCount <= size / 2 &&
      zeroCount <= size / 2) { // Return true if the amount of 0's and 1's is less than or equal to half of size
    return 1;
  }
  return 0;
}

// This function converts the bitmap, only including 0 to length, to an index of the cache.
int bitmapToIndex(int *bitmap, int size, int length) {
  int ones = 0;
  int last = 0;
  int numLength = 0;
  for (int i = 0; i < length; i++) {
    ones += bitmap[i];
    if (i > 0 && bitmap[i] == last) {
      numLength++;
    } else {
      numLength = 1;
    }
    last = bitmap[i];
  }
  return ((length * (size / 2 + 1) + ones) * 2 + last) * 3 + numLength; // This formula will give the index of the bitmap depending on the length, the number of 1's, the last bit, and the last sequence.
}

// This is the recursive formula.
int calculateLargestSum(int *array, int size, int *bitmap, int index, int *cache) {
  if (index == size) { // The base case
    return 0;
  }

  int bitmapIndex = bitmapToIndex(bitmap, size, index); // Get the index of the cache and check if the necessary value has already been cached.
  if (cache[bitmapIndex] != INT_MIN) {
    return cache[bitmapIndex];
  }

  int prevBitmap = bitmap[index]; // Otherwise calculate the next value and cache it.
  bitmap[index] = 0;
  int sum0 = INT_MIN;
  if (isValid(bitmap, size, index + 1)) {
    sum0 = calculateLargestSum(array, size, bitmap, index + 1, cache);
  }
  bitmap[index] = prevBitmap;

  bitmap[index] = 1;
  int sum1 = INT_MIN;
  if (isValid(bitmap, size, index + 1)) {
    int sum = calculateLargestSum(array, size, bitmap, index + 1, cache);
    if (sum != INT_MIN) {
      sum1 = array[index] + sum;
    }
  }
  bitmap[index] = prevBitmap;

  if (sum0 > sum1) {
    cache[bitmapIndex] = sum0;
  } else {
    cache[bitmapIndex] = sum1;
  }
  return cache[bitmapIndex];
}

int main(int argc, char *argv[]) {
  int size; // Get the input and build the cache.
  scanf("%d", &size);
  int *array = malloc(sizeof(int) * size);
  int *bitmap = calloc(size, sizeof(int));
  int cacheSize = (size + 1) * 2 * (size / 2 + 1) * 3;
  int *cache = malloc(sizeof(int) * cacheSize);

  for (int i = 0; i < size; i++) {
    scanf("%d", &array[i]);
  }

  for (int i = 0; i < cacheSize; i++) {
    cache[i] = INT_MIN;
  }

  int largestSum = calculateLargestSum(array, size, bitmap, 0, cache); // Print the result and free the memory.
  printf("%d\n", largestSum);

  free(array);
  free(bitmap);
  free(cache);
  return 0;
}