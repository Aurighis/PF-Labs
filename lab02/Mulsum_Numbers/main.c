/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Thu sep 17 2026*/
/*version : 1.0*/

/*Description:
 * This program determines if the user input is a mulsum number or not.
 * This is the case if the sum of the digits of the input are equal to the
 * product of the digits of the input.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int input;
  scanf("%d", &input);
  int sum = 0;
  int mul = 1;

  while (input != 0) {      // While the input is not equal to 0.
    int digit = input % 10; // Get the last digit of the input.
    sum += digit;           // Add it to the total sum.
    mul *= digit;           // Multiply it to the total multiplication.
    input /= 10;            // Divide the input by 10, and repeat.
  }

  if (sum == mul) { // If the sum and the multiplication are the same, it is a Muslum number.
    printf("YES\n");
  } else {
    printf("NO\n");
  }
  return 0;
}