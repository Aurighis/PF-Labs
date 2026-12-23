/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed sep 14 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if a certain row in the first collumn is able to traverse
 * a board only moving right, up-right, or down-right, so that it eventually
 * arrives at the last collumn.
 */

#include <stdio.h>
#include <stdlib.h>

/*
BOARD[Y][X]
. = 0
# = 1
*/

// Function to check if an x and y position is in bounds
int inBounds(int x, int y, int width, int height) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    return 1;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  int width, height;
  scanf("%d %d", &height, &width); // Read in the width and the height
  int **board = malloc(height * sizeof(int *)); // Allocate memory for board
  for (int i = 0; i < height; i++) {            // Loop through the height
    char line[width];
    scanf("%s", line); // Read in the input line by line
    board[i] =
        malloc(width * sizeof(int)); // Allocate memory for the width of each
                                     // row for both board and copyBoard
    for (int j = 0; j < width;
         j++) { // Loop through the width of the line that has been read in
      switch (line[j]) {
      case '.':
        board[i][j] = 0; // If it is a dot, represent it as a 0
        break;

      case '#':
        board[i][j] = 1; // If it is a #, represent it as a 1
        break;
      }
    }
  }

  int matrix[height][2]; // Create a 2xHEIGHT matrix
  for (int i = 0; i < height; i++) {
    matrix[i][1] = board[i][width - 1]; // Fill up the second collumn with the
                                        // last collumn of the board
  }

  for (int x = width - 2; x >= 0;
       x--) { // Loop decreasingly through the width of the board
    int curr = (x + width) % 2;     // This is the current index of the matrix
    int prev = (x + 1 + width) % 2; // This is the previous index of the matrix
    for (int y = 0; y < height; y++) { // Loop through the height
      if (board[y][x] ==
          1) { // If the board at this position is a #, the current collumn of
               // the matrix should also be a #
        matrix[y][curr] = 1;
      } else { // If the current position would be impossible to reach in the
               // current collumn of the matrix from the position in the
               // previous collumn of the matrix, the current position in the
               // current matrix should be a #
        if (y == 0) {
          if (matrix[y][prev] == 1 && matrix[y + 1][prev] == 1) {
            matrix[y][curr] = 1;
          } else {
            matrix[y][curr] = 0;
          }
        } else if (y == height - 1) {
          if (matrix[y][prev] == 1 && matrix[y - 1][prev] == 1) {
            matrix[y][curr] = 1;
          } else {
            matrix[y][curr] = 0;
          }
        } else {
          if (matrix[y][prev] == 1 && matrix[y - 1][prev] == 1 &&
              matrix[y + 1][prev] == 1) {
            matrix[y][curr] = 1;
          } else {
            matrix[y][curr] = 0;
          }
        }
      }
    }

    if (x == 0) {         // If the loop has reached the beginning of the board
      int firstPrint = 1; // The first print shouldn't include a space, this
                          // variable keeps track of that
      for (int y = 0; y < height; y++) { // Loop through the height
        if (matrix[y][curr] == 0) { // If the current value in the matrix is a
                                    // ., it shuold be printed
          if (firstPrint) {
            printf("%d", y);
            firstPrint = 0;
          } else {
            printf(" %d", y);
          }
        }
      }
      if (firstPrint) { // If nothing got printed, print impossible, otherwise
                        // print a new line
        printf("IMPOSSIBLE\n");
      } else {
        putchar('\n');
      }
    }
  }

  return 0;
}