/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri sep 11 2026*/
/*version : 1.0*/
/*Description:
 * This program computes the final grade based on 3 weighted inputs.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int grade1;
  int grade2;
  int grade3;
  int weight1;
  int weight2;
  int weight3;
  scanf("%d %d %d %d %d %d", &grade1, &grade2, &grade3, &weight1, &weight2, &weight3); // Read all the grades and weights.
  int finalGrade = (grade1 * weight1) + (grade2 * weight2) + (grade3 * weight3); // Compute the final grade times 100.

  int remainder = finalGrade % 50;
  if (remainder >= 25) {
    finalGrade = finalGrade + (50 - remainder); // Rounds the grade up to the nearest 50th.
  } else if (remainder < 25) {
    finalGrade -= remainder; // Rounds the grade down to the nearest 50th.
  }
  if ((finalGrade >= 550) && (finalGrade < 600)) { // Rounds the grade from 550-599 to 600.
    finalGrade = 600;
  }

  double output;
  int hundreds = finalGrade / 100;
  if (finalGrade % 100 != 0) {
    output = hundreds + 0.5;
    printf("%.1lf\n", output); // Prints the grade as a double if it is a half.
  } else {
    printf("%d\n", hundreds); // Prints the grade as an integer if it is a whole number.
  }
  return 0;
}