/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri sep 11 2026*/
/*version : 1.0*/
/*Description:
 * This program tests if the number input is a palindrome or if it could be rewritten as a palindrome.
 */

#include <stdio.h>

int main(int argc, char *argv[]) {
  int input;
  scanf("%d", &input);
  int hundreds = input / 100;
  int tens = (input % 100) / 10;
  int units = input % 10; // Break up the input number into its hundreds, tens, and units.
  if (input < 10) {
    printf("YES\n"); // If a number has only one digit, it is guaranteed to be a palindrome.
  } else if (input < 100) {
    if (input % 11 == 0) {
      printf("YES\n"); // Every number under 100 that is divisible by 11 is a palindrome.
    } else {
      printf("NO\n");
    }
  } else if ((hundreds == tens || tens == units || units == hundreds) &&
             ((hundreds + tens != 0) && (tens + units != 0) &&
              (units + hundreds != 0))) {
    printf("YES\n"); // For a 3 digit number, if one of the digits, except 0, is equal to the other, the number is a palindrome.
  } else {
    printf("NO\n");
  }
  return 0;
}