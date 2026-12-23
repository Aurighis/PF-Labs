/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed sep 23 2026*/
/*version : 1.0*/

/*Description:
 * This program determines if the user input is a cyclic multiple.
 */

#include <stdio.h>
#include <stdlib.h>

int gcd(int input1, int input2) { // This is a method for determining the greatest common divisor of two numbers.
  while (input2 != 0) {
    int r = input1 % input2;
    input1 = input2;
    input2 = r;
  }
  return input1;
}

int getNextCycle(int num, int numLength) { // This is a method for getting the next cycle of a number, eg: 501 --> 150
  if (num < 10)
    return num;
  int lastDigit = num % 10;
  int base = num / 10;
  int factor = 1;
  for (int i = 0; i < numLength - 1; i++) {
    factor *= 10;
  }
  return lastDigit * factor + base;
}

int getLength(int num) { // This is a method for getting the length of a number.
  int count = 0;
  while (num != 0) {
    num /= 10;
    count++;
  }
  return count;
}

int main(int argc, char *argv[]) {
  int input;
  scanf("%d", &input); // Get the user input.
  if (input < 10 && input > 1) { // If the number is less than 10 and greater than 1, print YES.
    printf("YES\n");
    return 0;
  } else if(input == 1) { // If the number is 1, print NO.
    printf("NO\n");
    return 0;
  }

  int inputLength = getLength(input);
  int lastCycle = input;
  int currentCycle = getNextCycle(lastCycle, inputLength);
  int pass = 1;
  while (currentCycle != input) { // While the program is looping through every cycle.
    if (gcd(currentCycle, lastCycle) == 1) { // If the greatest common divisor of this cycle and the previous cycle is 1, it means the test failed.
      pass = 0;
      break;
    }
    lastCycle = currentCycle;
    currentCycle = getNextCycle(currentCycle, inputLength); // Move on to the next cycle.
  }

  if (pass) {
    printf("YES\n"); // If the test passed, print YES, otherwise print NO.
  } else {
    printf("NO\n");
  }

  return 0;
}