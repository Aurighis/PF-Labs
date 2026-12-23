/*file    : enigma.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon oct 19 2026*/
/*version : 1.0*/

/*Description:
 * This program simulates the enigma machine! You have an input string, a
 * plugboard, and some rotors, after providing these, the program will return
 * the correct output.
 */

#include <stdio.h>
#include <stdlib.h>

// This is one pair in the plugboard (e.g. AM or PF)
typedef struct pair {
  char c1;
  char c2;
} pair;

// This function is responsible for encrypting the input string.
char encrypt(char input, int k, pair *pairs, int r, int *rotors) {
  for (int i = 0; i < k; i++) { // For every entry in the plugboard, check if the current character has to be swapped, if so, swap it!
    if (input == pairs[i].c1) {
      input = pairs[i].c2;
    } else if (input == pairs[i].c2) {
      input = pairs[i].c1;
    }
  }
  input -= 'A'; // Subtract 'A' from the input character (this makes all the next steps way easier!)
  int totSum = 0;
  for (int i = 0; i < r; i++) {
    totSum += rotors[i]; // Compute the total sum of the rotors.
  }
  totSum = totSum % 26; // Do mod 26 on the total sum.
  input = (input + totSum) % 26; // Add the total sum of the rotors to the input and do mod 26 again.
  input = 25 - input; // Mirror the input: A --> Z, Y --> B
  input -= totSum;    // Remove the total sum from the input.
  if (input < 0) { // If the input is now negative, make it not negative by subtracting the absolute value from 26 and doing mod 26 a few times.
    input = (26 - (abs(input) % 26)) % 26;
  }

  input += 'A'; // Add 'A' back to the input so that it becomes a real char again.

  for (int i = 0; i < k; i++) { // Check again if the character has to be swapped based on the plugboard.
    if (input == pairs[i].c1) {
      input = pairs[i].c2;
    } else if (input == pairs[i].c2) {
      input = pairs[i].c1;
    }
  }

  for (int i = 0; i < r; i++) { // Now the rotors have to be updated. Loop through all the rotors.
    rotors[i]++; // Add 1 to the current rotor.
    if (rotors[i] != 26 && i != r - 1) { // If the rotor is not 26 and it's not the last index, break out early.
      break;
    }
    rotors[i] = 0; // We know that the rotors[i] has to be 26 so set rotors[i] to 0.
  }

  return input; // Return the final result :3
}

int main(int argc, char *argv[]) {
  char c;
  char *text = malloc(sizeof(char)); // Allocate 1 character to the text array.
  int count = 1;
  int k, r;
  while (scanf("%c", &c) == 1 && c != '\n') { // While the program keeps reading in characters:
    text = realloc(text,count * sizeof(char)); // Allocate 1 more character to the text array using realloc (there's probably a better way to do this...)
    text[count - 1] = c; // Populate the array.
    count++;
  }
  count--;

  scanf("%d %d\n", &k, &r); // Read in the amount of entries in the plugboard and the amount of rotors.

  pair *pairs;  // This will be the plugboard.
  if (k != 0) { // If there is at least 1 entry in the plugboard:
    pairs = malloc(k * sizeof(pair)); // Allocate the amount of entries times the size of a pair to the actual plugboard array.
    char d; // The current character being read.
    int readFirstChar = 1;
    char firstChar; // Keep track of the first character of the pair being read.
    int count = 0;
    while (scanf("%c", &d) == 1 &&
           d != '\n') { // Keep reading in the characters from the user input.
      if (d == ' ') {   // If it's a space, just skip it.
        continue;
      }
      if (readFirstChar) { // If we're reading in the first char, set firstChar
                           // = the current char.
        firstChar = d;
        readFirstChar = 0;
      } else { // If not, we have all the information to construct a pair and to put it in the plugboard.
        pair p = {.c1 = firstChar, .c2 = d};
        pairs[count] = p;
        count++;
        readFirstChar = 1;
      }
    }
  }

  int *rotors = malloc(r * sizeof(int)); // Allocate memory for the rotors.
  int *copyRotors = malloc(r * sizeof(int)); // Have a copy of the rotors (for when we print them later on)
  for (int i = 0; i < r; i++) {
    scanf("%d", &rotors[i]);
    copyRotors[i] = rotors[i]; // Read in the rotor values and populate both rotors and copyRotors.
  }

  for (int i = 0; i < count; i++) {
    text[i] = encrypt(text[i], k, pairs, r, rotors); // Encrypt every character in the input string.
  }

  for (int i = 0; i < count; i++) {
    printf("%c", text[i]); // Print every encrypted character.
  }
  putchar('\n');
  printf("%d %d\n", k, r); // Print the amount of entries in the plugboard and the amount of rotors.
  if (k != 0) { // If there was at least 1 entry in the plugboard:
    for (int i = 0; i < k; i++) { // Print this entry / these entries!
      if (i == k - 1) {
        printf("%c%c", pairs[i].c1, pairs[i].c2);
      } else {
        printf("%c%c ", pairs[i].c1, pairs[i].c2);
      }
    }
    putchar('\n');
  }

  for (int i = 0; i < r; i++) { // Print all the rotors :3
    if (i == r - 1) {
      printf("%d", copyRotors[i]);
    } else {
      printf("%d ", copyRotors[i]);
    }
  }
  putchar('\n');

  if (k != 0) { // If we allocated memory for the plugboard, free it!
    free(pairs);
  }
  free(rotors);
  free(text); // Free all the other memory.

  return 0;
}