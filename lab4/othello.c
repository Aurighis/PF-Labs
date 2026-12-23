/*file    : othello.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue oct 13 2026*/
/*version : 1.0*/

/*Description:
 * This program outputs the board configuration of an Othello game for a set of
 * valid inputs.
 */

#include <stdio.h>
#include <stdlib.h>

/*
-1 = BLANK
0 = BLACK
1 = WHITE
BOARD[X][Y]
*/

typedef struct move { // Struct for the coordinates of a move
  int x;
  int y;
} move;

typedef enum dir {
  NW,
  W,
  SW,
  N,
  S,
  NE,
  E,
  SE
} dir; // Enum for the 8 directions

int getBoardData(int board[8][8], int x, int y) { // Gets a board cell's value
  if (x >= 0 && x < 8 && y >= 0 && y < 8) {       // Checks bounds
    return board[x][y]; // Returns the value of the cell
  }
  return -2; // Returns -2 if out of bounds
}

// This method determines if certain pieces in a direction have to be flipped or not.
void flip(int board[8][8], dir dir, int x, int y, int startData) {
  int flipCount = 0;       // Counts the amount of pieces to flip
  int curData = startData; // Stores the current value of the cell
  int dx = x;              // Tracks the current column
  int dy = y;              // Tracks the current row
  switch (dir) {           // Checks the direction
  case NW:
    while (curData ==
           startData) { // Searches in a direction for a boundary piece
      dx--;
      dy--;
      flipCount++;
      curData = getBoardData(board, dx, dy); // Reads the next cell
    }
    if (curData == !startData) { // Checks for a piece of the current player
      for (int i = 0; i < flipCount; i++) { // Flips the captured pieces
        board[x][y] = !startData;
        x--;
        y--;
      }
    }
    break;

    // The rest of the code in this function is just like the previous case but
    // then for all the other directions.
  case W:
    while (curData == startData) {
      dx--;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        x--;
      }
    }
    break;

  case SW:
    while (curData == startData) {
      dx--;
      dy++;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        x--;
        y++;
      }
    }
    break;
  case N:
    while (curData == startData) {
      dy--;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        y--;
      }
    }
    break;
  case S:
    while (curData == startData) {
      dy++;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        y++;
      }
    }
    break;
  case NE:
    while (curData == startData) {
      dx++;
      dy--;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        x++;
        y--;
      }
    }
    break;
  case E:
    while (curData == startData) {
      dx++;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        x++;
      }
    }
    break;
  case SE:
    while (curData == startData) { // S
      dx++;
      dy++;
      flipCount++;
      curData = getBoardData(board, dx, dy);
    }
    if (curData == !startData) {
      for (int i = 0; i < flipCount; i++) {
        board[x][y] = !startData;
        x++;
        y++;
      }
    }
    break;
  }
}

// Updates the board with 1 move.
void updateBoard(int board[8][8], move move, int isBlack) {
  dir dir = -1;                       // Initializes the direction counter
  board[move.x][move.y] = !isBlack;   // Places the current piece
  for (int dx = -1; dx < 2; dx++) {   // Checks adjacent columns
    for (int dy = -1; dy < 2; dy++) { // Checks adjacent rows
      if (dx == 0 && dy == 0) {       // Skips the placed piece
        continue;
      }
      dir++; // Selects the next direction
      int data = getBoardData(board, move.x + dx,
                              move.y + dy); // Reads the adjacent cell
      if (data != -2) {    // Checks that the cell is on the board
        if (isBlack) {     // Checks for a black move
          if (data != 1) { // Skips cells without a white piece
            continue;
          }
          flip(board, dir, move.x + dx, move.y + dy,
               data); // Attempts to flip white pieces
        } else {
          if (data != 0) { // Skips cells without a black piece
            continue;
          }
          flip(board, dir, move.x + dx, move.y + dy,
               data); // Attempts to flip black pieces
        }
      }
    }
  }
}

int getBoardChar(int character) { // Converts a cell value to a character
  switch (character) {
  case -1:
    return '.'; // Represents an empty cell

  case 0:
    return 'B'; // Represents a black piece

  case 1:
    return 'W'; // Represents a white piece
  }
  return '!'; // Represents an invalid value
}

void printBoard(int board[8][8]) {        // Prints the board
  int index = 1;                          // Initializes the row number
  for (int y = 0; y < 8; y++) {           // Loops through the rows
    printf("%d", index);                  // Prints the row number
    for (int x = 0; x < 8; x++) {         // Loops through the columns
      putchar(getBoardChar(board[x][y])); // Prints the cell
    }
    putchar('\n'); // Starts a new line
    index++;       // Increments the row number
  }
  printf(" abcdefgh\n"); // Prints the column labels
}

int main(int argc, char *argv[]) { // Starts the program
  int board[8][8];                 // Creates the game board
  for (int x = 0; x < 8; x++) {    // Loops through columns
    for (int y = 0; y < 8; y++) {  // Loops through rows
      board[x][y] = -1;            // Sets each cell to empty
    }
  }
  board[3][3] = 1; // Places the initial white piece
  board[4][3] = 0; // Places the initial black piece
  board[3][4] = 0; // Places the initial black piece
  board[4][4] = 1; // Places the initial white piece

  move moves[60];      // Stores the moves
  int movesLength = 0; // Counts the moves
  int readX = 1;       // Tracks which coordinate to read
  char c;              // Stores the input character
  int x = 0;           // Stores the column coordinate

  while (scanf("%c", &c) == 1) { // Reads input characters
    if (c == ' ') {              // Skips spaces
      continue;
    }
    if (readX) { // Reads the column coordinate
      readX = 0;
      x = c - '`'; // Converts the letter to a number
    } else {       // Reads the row coordinate
      readX = 1;
      move move = {.x = x - 1,
                   .y = c - '0' -
                        1};      // Converts coordinates to zero-based indices
      moves[movesLength] = move; // Stores the move
      movesLength++;             // Increments the move count
    }
  }

  int isBlack = 1;                         // Black plays first
  for (int i = 0; i < movesLength; i++) {  // Processes all moves
    updateBoard(board, moves[i], isBlack); // Updates the board
    if (isBlack) {                         // Switches to white
      isBlack = 0;
    } else { // Switches to black
      isBlack = 1;
    }
  }

  printBoard(board); // Displays the final board

  return 0;
}