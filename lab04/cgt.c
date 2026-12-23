/*file    : cgt.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue oct 13 2026*/
/*version : 1.0*/

/*Description:
 * This program calculates how many iterations are necessary for a board to
 * become stable when following Conway's game of Takuzu.
 */

#include <stdio.h>
#include <stdlib.h>

/*
BOARD[Y][X]
*/

// Function to check if one board perfectly matches another
int sameBoard(int **board1, int **board2, int width, int height) {
  for (int y = 0; y < height; y++) {      // Loop through the height
    for (int x = 0; x < width; x++) {     // Loop through the width
      if (board1[y][x] != board2[y][x]) { // If the values at a particular
                                          // position don't match, return 0
        return 0;
      }
    }
  }
  return 1; // If all values matched, return 1
}

// This function checks if a coordinate is in bounds
int inBounds(int x, int y, int width, int height) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    return 1;
  }
  return 0;
}

// This function computes the next iteration of board and stores it in copyBoard
void iterate(int **board, int **copyBoard, int width, int height) {
  int yplus1 = -1;
  int yminus1 = -1;
  int yplus2 = -1;
  int yminus2 = -1;
  int xplus1 = -1;
  int xminus1 = -1;
  int xplus2 = -1;
  int xminus2 =
      -1; // Initialise all the appropiate values for one neighbouring cell
  for (int y = 0; y < height; y++) { // Loop through every position in board
    for (int x = 0; x < width; x++) {
      if (board[y][x] != -1) { // If the board already has a value, copy this
                               // value over to copyBoard
        copyBoard[y][x] = board[y][x];
        continue;
      }

      yplus1 = -1;
      yminus1 = -1;
      yplus2 = -1;
      yminus2 = -1;
      xplus1 = -1;
      xminus1 = -1;
      xplus2 = -1;
      xminus2 = -1; // Reset the values for the neighbouring cells

      // Check if the neighbouring cells are in bounds, if they are, populate
      // them
      if (inBounds(x, y + 1, width, height)) {
        yplus1 = board[y + 1][x];
      }
      if (inBounds(x, y + 2, width, height)) {
        yplus2 = board[y + 2][x];
      }
      if (inBounds(x, y - 1, width, height)) {
        yminus1 = board[y - 1][x];
      }
      if (inBounds(x, y - 2, width, height)) {
        yminus2 = board[y - 2][x];
      }
      if (inBounds(x + 1, y, width, height)) {
        xplus1 = board[y][x + 1];
      }
      if (inBounds(x + 2, y, width, height)) {
        xplus2 = board[y][x + 2];
      }
      if (inBounds(x - 1, y, width, height)) {
        xminus1 = board[y][x - 1];
      }
      if (inBounds(x - 2, y, width, height)) {
        xminus2 = board[y][x - 2];
      }

      if (xplus1 == xminus1 &&
          xplus1 != -1) { // If the values to the left and to the right are the
                          // same, become the opposite value
        copyBoard[y][x] = !xplus1;
        continue;
      }
      if (yplus1 == yminus1 &&
          yplus1 != -1) { // If the values above and below are the same, become
                          // the opposite value
        copyBoard[y][x] = !yplus1;
        continue;
      }
      if (xplus1 == xplus2 &&
          xplus1 != -1) { // If the two values to the right are the same, become
                          // the opposite value
        copyBoard[y][x] = !xplus1;
        continue;
      }
      if (xminus1 == xminus2 &&
          xminus1 != -1) { // If the two values to the left are the same, become
                           // the opposite value
        copyBoard[y][x] = !xminus1;
        continue;
      }
      if (yplus1 == yplus2 && yplus1 != -1) { // If the two values below are the
                                              // same, become the opposite value
        copyBoard[y][x] = !yplus1;
        continue;
      }
      if (yminus1 == yminus2 &&
          yminus1 != -1) { // If the two values above are the same, become the
                           // opposite value
        copyBoard[y][x] = !yminus1;
        continue;
      }

      copyBoard[y][x] = -1; // If nothing happened, copy an empty cell over
    }
  }
}

int main(int argc, char *argv[]) {
  int width, height;
  scanf("%d %d", &height, &width); // Read in the width and the height
  int **board = malloc(
      height * sizeof(int *)); // Allocate memory for both board and copyBoard
  int **copyBoard = malloc(height * sizeof(int *));
  for (int i = 0; i < height; i++) { // Loop through the height
    char line[width];
    scanf("%s", line); // Read in the input line by line
    board[i] =
        malloc(width * sizeof(int)); // Allocate memory for the width of each
                                     // row for both board and copyBoard
    copyBoard[i] = malloc(width * sizeof(int));
    for (int j = 0; j < width;
         j++) { // Loop through the width of the line that has been read in
      switch (line[j]) {
      case '.':
        board[i][j] = -1; // If it's a dot, represent it in the board as a -1
        break;

      case '0':
        board[i][j] = 0; // If it's a 0, represent it as a 0
        break;

      case '1':
        board[i][j] = 1; // If it's a 1, represent it as a 1
        break;
      }
    }
  }

  int totalIterations = -1; // Have a number of total iterations
  while (sameBoard(board, copyBoard, width, height) !=
         1) {          // While the board and the copyBoard aren't the same
    totalIterations++; // Increase the number of iterations
    if (totalIterations % 2 == 0) {
      iterate(board, copyBoard, width, height); // Iterate over the board
    } else {
      iterate(copyBoard, board, width, height);
    }
  }
  printf("%d\n", totalIterations); // Print the number of total iterations

  return 0;
}