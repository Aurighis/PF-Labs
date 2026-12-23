/*file    : problem4.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed dec 16 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if a set of numbers can be multiplied with one another such that the output set is contained within it.
 */

#include <stdio.h>
#include <stdlib.h>

// Function to check if a solution is valid (if all numbers in the output set are 1).
int validSolution(int size2, int *set2) {
  for (int i = 0; i < size2; i++) {
    if (set2[i] != 1) {
      return 0;
    }
  }
  return 1;
}

// Function to print the solution.
void printSolution(int *input, int *used, int *output, int size1, int size2) {
  for (int i = 0; i < size2; i++) {
    printf("%d=", output[i]);
    int firstPrint = 1;
    for (int j = 0; j < size1; j++) {
      if (used[j] == i) {
        if (firstPrint) {
          printf("%d", input[j]);
          firstPrint = 0;
        } else {
          printf("*%d", input[j]);
        }
      }
    }
    putchar('\n');
  }
}

// The recursive function to check if dividing an output by an input number yields all 1's.
int isValid(int size1, int size2, int *set1, int *set2, int *used, int *copy) {
  if (validSolution(size2, set2)) { // The base case.
    printSolution(set1, used, copy, size1, size2);
    return 1;
  }

  int i = size1 - 1; // Select the last valid index.
  while (i >= 0 && used[i] != -1) {
    i--;
  }
  if (i < 0) {
    return 0; // Return early if no index is valid.
  }

  for (int j = 0; j <= size2; j++) { // Loop through the output numbers, if they can be divided with the selected input number, divide them.
    int shouldSkip = (j == size2);
    if (!shouldSkip && set2[j] % set1[i] != 0) {
      continue;
    }
    used[i] = shouldSkip ? -2 : j;
    if (!shouldSkip) {
      set2[j] /= set1[i];
    }
    int valid = isValid(size1, size2, set1, set2, used, copy);
    if (!shouldSkip) {
      set2[j] *= set1[i];
    }
    used[i] = -1;

    if (valid) {
      return 1;
    }
  }
  return 0;
}

// Function that swaps two indices in an array.
void swap(int idx1, int idx2, int *arr) {
  int temp = arr[idx1];
  arr[idx1] = arr[idx2];
  arr[idx2] = temp;
}

// The partition function for the quicksort algorithm.
int partition(int length, int arr[]) {
  int left = 0;
  int right = length;
  swap(0, rand() % length, arr);
  int pivot = arr[0];
  while (left < right) {
    while ((left < right) && (arr[left] <= pivot)) {
      left++;
    }
    while ((left < right) && (pivot < arr[right - 1])) {
      right--;
    }
    if (left < right) {
      swap(left, right - 1, arr);
    }
  }
  left--;
  arr[0] = arr[left];
  arr[left] = pivot;
  return left;
}

// The quicksort algorithm as shown in the slides.
void quickSort(int length, int *arr) {
  if (length <= 1) {
    return;
  }
  int boundary = partition(length, arr);
  quickSort(boundary, arr);
  quickSort(length - boundary - 1, &arr[boundary + 1]);
}

int main(int argc, char *argv[]) {
  int size1, size2; // Read in the input and create all the necessary arrays.
  scanf("%d %d", &size1, &size2);
  int *set1 = malloc(sizeof(int) * size1);
  int *set2 = malloc(sizeof(int) * size2);
  int *copy = malloc(sizeof(int) * size2);
  int *used = malloc(sizeof(int) * size1);

  for (int i = 0; i < size1; i++) {
    scanf("%d", &set1[i]);
  }
  quickSort(size1, set1); // Perform quicksort on the input to make sure that it's printed in the correct way.

  for (int i = 0; i < size2; i++) {
    scanf("%d", &set2[i]);
    copy[i] = set2[i];
  }

  for (int i = 0; i < size1; i++) {
    used[i] = -1;
  }

  if (!isValid(size1, size2, set1, set2, used, copy)) { // If no solution is found, print that.
    printf("IMPOSSIBLE\n");
  }

  free(set1); // Free the memory.
  free(set2);
  free(copy);
  free(used);
  return 0;
}