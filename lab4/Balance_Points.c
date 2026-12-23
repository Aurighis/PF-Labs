/*file    : Balance_Points.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed oct 14 2026*/
/*version : 1.0*/

/*Description:
 * This program prints the balance points of a two-dimensional matrix.
 */

#include <stdio.h>
#include <stdlib.h>

int readBoard(int **sums, int width,
              int height) { // Reads the board and calculates cumulative sums
  int total = 0;            // Stores the total sum of all values

  for (int i = 0; i < height; i++) { // Iterates through each row
    sums[i] =
        malloc(width * sizeof(int)); // Allocates memory for the current row
    int sumCurRow = 0; // Stores the cumulative sum of the current row
    for (int j = 0; j < width; j++) { // Iterates through each column
      int n;                          // Stores the current input value
      scanf("%d", &n);                // Reads the next value
      total += n;                     // Adds the value to the total sum
      sumCurRow += n;                 // Updates the current row sum
      sums[i][j] = sumCurRow;         // Stores the row's cumulative sum
      if (i > 0) {                    // Checks if a previous row exists
        sums[i][j] +=
            sums[i - 1][j]; // Adds the cumulative sum of previous rows
      }
    }
  }

  return total; // Returns the total sum of the board
}

int sum(int **sums, int i1, int i2, int j1,
        int j2) {         // Calculates the sum of a rectangular region
  int tot = sums[i2][j2]; // Gets the cumulative sum at the bottom-right corner

  if (i1 > 0) {              // Checks if rows above the region must be excluded
    tot -= sums[i1 - 1][j2]; // Removes the sums of the rows above
  }

  if (j1 > 0) {              // Checks if columns to the left must be excluded
    tot -= sums[i2][j1 - 1]; // Removes the sums of the columns to the left
  }

  if (i1 > 0 && j1 > 0) {        // Checks if the excluded regions overlap
    tot += sums[i1 - 1][j1 - 1]; // Adds back the overlapping region
  }

  return tot; // Returns the sum of the selected region
}

int main(int argc, char *argv[]) { // Starts the program
  int rows, cols;                  // Stores the board dimensions
  scanf("%d %d", &rows, &cols);    // Reads the number of rows and columns

  int **addedSums =
      malloc(rows * sizeof(int *)); // Allocates memory for the row pointers
  int totalSum = readBoard(
      addedSums, cols, rows); // Reads the board and calculates cumulative sums
  int target = totalSum / 4;  // Calculates the required sum for each quarter
  int numOfBalances = 0;      // Counts valid balancing positions

  if (totalSum % 4 !=
      0) { // Checks if the total can be divided into four equal parts
    printf("UNBALANCED\n"); // Prints that the board cannot be balanced
    return 0;               // Ends the program
  }

  for (int i = 0; i < rows; i++) {   // Iterates through each row
    for (int j = 0; j < cols; j++) { // Iterates through each column
      if (sum(addedSums, 0, i, 0, j) == target && // Checks the top-left region
          sum(addedSums, 0, i, j + 1, cols - 1) ==
              target && // Checks the top-right region
          sum(addedSums, i + 1, rows - 1, 0, j) ==
              target) { // Checks the bottom-left region

        numOfBalances++;         // Increments the number of valid positions
        printf("%d %d\n", i, j); // Prints the balancing position
      }
    }
  }

  if (numOfBalances == 0) { // Checks if no balancing position was found
    printf("UNBALANCED\n"); // Prints that the board is unbalanced
  }

  return 0; // Ends the program successfully
}