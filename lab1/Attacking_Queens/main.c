/*file    : main.c*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Fri sep 11 2026*/
/*version : 1.0*/

/*Description:
 * This program checks if two queens attack each other.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  char notationLetter1, notationLetter2;
  int notationx1, notationy1, notationx2, notationy2;
  scanf("%c%d %c%d", &notationLetter1, &notationy1, &notationLetter2, &notationy2);  //Read the chess notations in the format char,int.
  notationx1 = notationLetter1 - 96;  //Convert the two chars to integer coordinates by removing 96 from their ascii codes.
  notationx2 = notationLetter2 - 96;
  if ((notationx1 == notationx2) || (notationy1 == notationy2)) {  //Check if the X or the Y coordinate matches.
    printf("YES\n");
  } else {
    int verticalDifference;
    verticalDifference = notationy1 - notationy2;  //Compute the vertical difference between the two queens.
    if ((notationx2 + verticalDifference == notationx1) || (notationx2 - verticalDifference == notationx1)) {  //Check if the vertical distance is equal to the horizontal distance.
      printf("YES\n");
    } else {
      printf("NO\n");
    }
  }
  return 0;
}