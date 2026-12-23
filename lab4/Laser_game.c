/* file    : Laser_game.c */
/* author  : Stella Aurighi (A.Aurighi@student.rug.nl) */
/* date    : Fri oct 9 2026 */
/* version : 1.0 */

/* Description:
 * This program simulates a laser reflecting off mirrors
 * and displays its path throughout the board.
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * Board character codes:
 * . = 0
 * / = 1
 * \ = 2
 * > = 3
 * < = 4
 * ^ = 5
 * v = 6
 * BOARD[HEIGHT][WIDTH]
 */

// Laser movement directions
typedef enum dir { UP, DOWN, LEFT, RIGHT } dir;

// Laser position and direction
typedef struct laser {
  int x;
  int y;
  dir direction;
} laser;

// Check if the laser is inside the board
int checkBounds(laser pos, int width, int height) {
  if (pos.x >= 0 && pos.x < width && pos.y >= 0 && pos.y < height) {
    return 1;
  }
  return 0;
}

// Convert board codes to characters
char recode(int code) {
  switch (code) {
  case 0:
    return '.';

  case 1:
    return '/';

  case 2:
    return '\\';

  case 3:
    return '>';

  case 4:
    return '<';

  case 5:
    return '^';

  case 6:
    return 'v';
  }
  return '0';
}

// This function moves the laser and handles mirror reflections
laser moveTo(laser newPos, int **board) {
  if (board[newPos.y][newPos.x] == 1 ||
      board[newPos.y][newPos.x] ==
          2) { // If the board at this position is a mirror.
    // Change the direction of the laser based on what type of mirror it is and
    // in which way the laser is approaching the mirror.
    if (board[newPos.y][newPos.x] == 1) {
      switch (newPos.direction) {
      case UP:
        newPos.direction = RIGHT;
        break;

      case DOWN:
        newPos.direction = LEFT;
        break;

      case RIGHT:
        newPos.direction = UP;
        break;

      case LEFT:
        newPos.direction = DOWN;
        break;
      }
    } else {
      switch (newPos.direction) {
      case UP:
        newPos.direction = LEFT;
        break;

      case DOWN:
        newPos.direction = RIGHT;
        break;

      case RIGHT:
        newPos.direction = DOWN;
        break;

      case LEFT:
        newPos.direction = UP;
        break;
      }
    }
  } else {
    // Just change the board and keep the direction as is.
    switch (newPos.direction) {
    case UP:
      board[newPos.y][newPos.x] = 5;
      break;

    case DOWN:
      board[newPos.y][newPos.x] = 6;
      break;

    case RIGHT:
      board[newPos.y][newPos.x] = 3;
      break;

    case LEFT:
      board[newPos.y][newPos.x] = 4;
      break;
    }
  }
  return newPos; // Return the new position
}

// Find the laser's starting position and direction
laser getStartingPoint(int **board, int width, int height) {
  laser l;

  // Search the board for the starting symbol
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (board[i][j] >= 3) {
        // Set the initial direction
        switch (board[i][j]) {
        case 3:
          l.direction = RIGHT;
          break;

        case 4:
          l.direction = LEFT;
          break;

        case 5:
          l.direction = UP;
          break;

        case 6:
          l.direction = DOWN;
          break;
        }

        // Store the starting coordinates in l
        l.x = j;
        l.y = i;
        break;
      }
    }
  }
  return l; // Return the laser
}

int main(int argc, char *argv[]) {
  int width, height;

  // Read the board dimensions
  scanf("%d %d", &height, &width);

  // Allocate memory for the board rows
  int **board = malloc(height * sizeof(int *));
  for (int i = 0; i < height; i++) { // Loop through every row
    char line[width];

    // Read this current row
    scanf("%s", line);
    board[i] =
        malloc(width * sizeof(int)); // Allocate memory for this current row

    // For every character in the row, assign a number to it based on the
    // character and add it to the board.
    for (int j = 0; j < width; j++) {
      switch (line[j]) {
      case '.':
        board[i][j] = 0;
        break;

      case '/':
        board[i][j] = 1;
        break;

      case '\\':
        board[i][j] = 2;
        break;

      case '>':
        board[i][j] = 3;
        break;

      case '<':
        board[i][j] = 4;
        break;

      case '^':
        board[i][j] = 5;
        break;

      case 'v':
        board[i][j] = 6;
        break;
      }
    }
  }

  // Get the laser's initial position
  laser position = getStartingPoint(board, width, height);

  // While the laser is inside of the board
  while (checkBounds(position, width, height)) {
    // Move in the current direction, then check if that position is in bounds
    // and update the position.
    switch (position.direction) {
    case UP:
      position.y -= 1;
      if (!checkBounds(position, width, height)) {
        break;
      }
      position = moveTo(position, board);
      break;

    case DOWN:
      position.y += 1;
      if (!checkBounds(position, width, height)) {
        break;
      }
      position = moveTo(position, board);
      break;

    case RIGHT:
      position.x += 1;
      if (!checkBounds(position, width, height)) {
        break;
      }
      position = moveTo(position, board);
      break;

    case LEFT:
      position.x -= 1;
      if (!checkBounds(position, width, height)) {
        break;
      }
      position = moveTo(position, board);
      break;
    }
  }

  // Print the completed board
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      printf("%c", recode(board[y][x]));
    }
    putchar('\n');
  }

  // Free all the memory
  for (int i = 0; i < height; i++) {
    free(board[i]);
  }
  free(board);

  return 0;
}