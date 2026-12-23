/*file    : problem2.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue dec 15 2026*/
/*version : 1.0*/

/*Description:
 * This program checks whether a certain checkers board is solvable for one
 * single white checker.
 */

#include <stdio.h>
#include <stdlib.h>

// Helper function to check if coordinates are in bounds.
int inBounds(int x, int y, int size) {
  if (x >= 0 && x < size && y >= 0 && y < size) {
    return 1;
  }
  return 0;
}

// The recursive function that checks if the board can be solved.
int possible(int **board, int size, int numBlack, int posX, int posY) {
  if (numBlack == 0) { // The base case.
    return 1;
  }

  if (inBounds(posX + 1, posY + 1, size)) { // Look in all 4 diagonal directions, if the white checker can move in that direction, move it and recurse.
    if (board[posY + 1][posX + 1] == 0) {
      if (inBounds(posX + 2, posY + 2, size)) {
        if (board[posY + 2][posX + 2] == -1) {
          board[posY][posX] = -1;
          board[posY + 1][posX + 1] = -1;
          board[posY + 2][posX + 2] = 1;
          if (possible(board, size, numBlack - 1, posX + 2, posY + 2)) {
            return 1;
          }
          board[posY][posX] = 1; // If the recursion doesn't yield a correct result, move the checkers back and try a different combination.
          board[posY + 1][posX + 1] = 0;
          board[posY + 2][posX + 2] = -1;
        }
      }
    }
  }
  if (inBounds(posX + 1, posY - 1, size)) {
    if (board[posY - 1][posX + 1] == 0) {
      if (inBounds(posX + 2, posY - 2, size)) {
        if (board[posY - 2][posX + 2] == -1) {
          board[posY][posX] = -1;
          board[posY - 1][posX + 1] = -1;
          board[posY - 2][posX + 2] = 1;
          if (possible(board, size, numBlack - 1, posX + 2, posY - 2)) {
            return 1;
          }
          board[posY][posX] = 1;
          board[posY - 1][posX + 1] = 0;
          board[posY - 2][posX + 2] = -1;
        }
      }
    }
  }
  if (inBounds(posX - 1, posY + 1, size)) {
    if (board[posY + 1][posX - 1] == 0) {
      if (inBounds(posX - 2, posY + 2, size)) {
        if (board[posY + 2][posX - 2] == -1) {
          board[posY][posX] = -1;
          board[posY + 1][posX - 1] = -1;
          board[posY + 2][posX - 2] = 1;
          if (possible(board, size, numBlack - 1, posX - 2, posY + 2)) {
            return 1;
          }
          board[posY][posX] = 1;
          board[posY + 1][posX - 1] = 0;
          board[posY + 2][posX - 2] = -1;
        }
      }
    }
  }
  if (inBounds(posX - 1, posY - 1, size)) {
    if (board[posY - 1][posX - 1] == 0) {
      if (inBounds(posX - 2, posY - 2, size)) {
        if (board[posY - 2][posX - 2] == -1) {
          board[posY][posX] = -1;
          board[posY - 1][posX - 1] = -1;
          board[posY - 2][posX - 2] = 1;
          if (possible(board, size, numBlack - 1, posX - 2, posY - 2)) {
            return 1;
          }
          board[posY][posX] = 1;
          board[posY - 1][posX - 1] = 0;
          board[posY - 2][posX - 2] = -1;
        }
      }
    }
  }
  return 0; // If no combinations work, return false.
}

int main(int argc, char *argv[]) {
  int size;
  int numBlack = 0;
  int x, y;
  scanf("%d\n", &size);
  int **board = malloc(sizeof(int *) * size); // Read in the input for the size and the board.
  for (int i = 0; i < size; i++) {
    board[i] = malloc(sizeof(int) * size);
    for (int j = 0; j < size; j++) {
      char c = getchar();
      if (c == '.') {
        board[i][j] = -1;
      } else if (c == 'B') {
        board[i][j] = 0;
        numBlack++;
      } else if (c == 'W') {
        board[i][j] = 1;
        x = j;
        y = i;
      }
    }
    getchar();
  }

  if (possible(board, size, numBlack, x, y)) { // If it is possible to solve the board, print that.
    printf("YES\n");
  } else {
    printf("NO\n");
  }

  for (int i = 0; i < size; i++) { // Free the memory.
    free(board[i]);
  }
  free(board);
  return 0;
}