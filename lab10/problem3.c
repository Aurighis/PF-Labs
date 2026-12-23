/*file    : problem3.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Tue dec 15 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if there is a sequence of characters in a block that writes a certain word, if there is, it prints the block where this sequence is contained.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct that defines the position.
typedef struct Pos {
  int x;
  int y;
} Pos;

Pos INVALID = {.x = -1, .y = -1};

// Function to check if coordinates are in bounds.
int inBounds(int x, int y, int width, int height) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    return 1;
  }
  return 0;
}

// Function to check if a certain position is contained in an array.
int posInArr(Pos p, Pos *arr, int size) {
  for (int i = 0; i < size; i++) {
    if (p.x == arr[i].x && p.y == arr[i].y) {
      return 1;
    }
  }
  return 0;
}

// Function to print the final result.
void printResult(Pos *sequence, int sequenceSize, char **board) {
  int minX = INT_MAX;
  int maxX = INT_MIN;
  int minY = INT_MAX;
  int maxY = INT_MIN;
  for (int i = 0; i < sequenceSize; i++) { // First find the x,y boundaries.
    if (sequence[i].x < minX) {
      minX = sequence[i].x;
    }
    if (sequence[i].x > maxX) {
      maxX = sequence[i].x;
    }
    if (sequence[i].y < minY) {
      minY = sequence[i].y;
    }
    if (sequence[i].y > maxY) {
      maxY = sequence[i].y;
    }
  }

  for (int y = minY; y <= maxY; y++) { // Then, loop through those boundaries and print either the character or a dot.
    for (int x = minX; x <= maxX; x++) {
      Pos current = {.x = x, .y = y};
      if (posInArr(current, sequence, sequenceSize)) {
        putchar(board[y][x]);
      } else {
        putchar('.');
      }
    }
    putchar('\n');
  }
}

// The recursive function that finds if there is a sequence of characters that is equal to the word.
int recurse(Pos *sequence, int sequenceSize, char **board, char *word, int wordLength, int width, int height) {
  if (sequenceSize == wordLength) {
    return 1;
  }
  Pos currentPos = sequence[sequenceSize - 1];
  if (inBounds(currentPos.x + 1, currentPos.y, width, height)) { // For every direction, try moving in that direction and first check if it's in bounds.
    if (board[currentPos.y][currentPos.x + 1] == word[sequenceSize]) { // Then check if the character at this new position is equal to the next character in the word.
      Pos newPos = {.x = currentPos.x + 1, .y = currentPos.y};
      if (!posInArr(newPos, sequence, sequenceSize)) { // Finally, check if this position hasn't already occured in the sequence.
        sequence[sequenceSize] = newPos;
        if (recurse(sequence, sequenceSize + 1, board, word, wordLength, width, height)) {
          return 1;
        }
        sequence[sequenceSize] = INVALID;
      }
    }
  }
  if (inBounds(currentPos.x - 1, currentPos.y, width, height)) { // Do the same for all the other directions.
    if (board[currentPos.y][currentPos.x - 1] == word[sequenceSize]) {
      Pos newPos = {.x = currentPos.x - 1, .y = currentPos.y};
      if (!posInArr(newPos, sequence, sequenceSize)) {
        sequence[sequenceSize] = newPos;
        if (recurse(sequence, sequenceSize + 1, board, word, wordLength, width, height)) {
          return 1;
        }
        sequence[sequenceSize] = INVALID;
      }
    }
  }
  if (inBounds(currentPos.x, currentPos.y + 1, width, height)) {
    if (board[currentPos.y + 1][currentPos.x] == word[sequenceSize]) {
      Pos newPos = {.x = currentPos.x, .y = currentPos.y + 1};
      if (!posInArr(newPos, sequence, sequenceSize)) {
        sequence[sequenceSize] = newPos;
        if (recurse(sequence, sequenceSize + 1, board, word, wordLength, width, height)) {
          return 1;
        }
      }
    }
  }
  if (inBounds(currentPos.x, currentPos.y - 1, width, height)) {
    if (board[currentPos.y - 1][currentPos.x] == word[sequenceSize]) {
      Pos newPos = {.x = currentPos.x, .y = currentPos.y - 1};
      if (!posInArr(newPos, sequence, sequenceSize)) {
        sequence[sequenceSize] = newPos;
        if (recurse(sequence, sequenceSize + 1, board, word, wordLength, width, height)) {
          return 1;
        }
        sequence[sequenceSize] = INVALID;
      }
    }
  }
  return 0;
}

// Function that gets called to start the recursion, it loops through the board to find the starting character(s).
int possible(int width, int height, Pos *sequence, char **board, char *word, int wordLength) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (board[y][x] == word[0]) {
        Pos p = {.x = x, .y = y};
        sequence[0] = p;
        if (recurse(sequence, 1, board, word, wordLength, width, height)) {
          return 1;
        }
        sequence[0] = INVALID;
      }
    }
  }
  return 0;
}

int main(int argc, char *argv[]) {
  int width, height;

  scanf("%d %d", &height, &width); // Read in the input.
  char *word = malloc(sizeof(char) * width * height);
  scanf("%s\n", word);
  int wordLength = strlen(word);
  char **board = malloc(sizeof(char *) * height);
  for (int i = 0; i < height; i++) {
    board[i] = malloc(sizeof(char) * width);
    for (int j = 0; j < width; j++) {
      board[i][j] = getchar();
    }
    getchar();
  }

  Pos *sequence = malloc(sizeof(Pos) * wordLength);

  for (int i = 0; i < wordLength; i++) {
    sequence[i] = INVALID;
  }

  if (possible(width, height, sequence, board, word, wordLength)) { // Start the recursion and print accordingly.
    printResult(sequence, wordLength, board);
  } else {
    printf("IMPOSSIBLE\n");
  }

  free(word); // Free the memory.
  for (int i = 0; i < height; i++) {
    free(board[i]);
  }
  free(board);
  free(sequence);
  return 0;
}