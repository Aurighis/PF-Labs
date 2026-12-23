/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri sep 11 2026*/
/*version : 1.0*/
/*Description:
 * This program calculates the number of packages the teacher needs for the amount of exams, sheets, and pages.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int numExams, numSheets, numPages;
  scanf("%d %d %d", &numExams, &numSheets,
        &numPages); // Read the number of exams, sheets, and pages.
  int numPackages = (numExams * numSheets) / numPages;
  if ((numExams * numSheets) % numPages != 0) {
    /* If the number of exams multiplied by the number of sheets is not
      divisible by the number of pages, the number of packages should
      increment by one to provide the missing pages.
    */
    numPackages++;
  }
  printf("%d\n", numPackages);
  return 0;
}