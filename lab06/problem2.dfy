/*file    : problem2.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Ensures that y == X while requiring: 7*X - 3 < x < 7*X + 5
 */

method exercise2(x: int, ghost X: int) returns (y: int)
  requires 7*X - 3 < x < 7*X + 5
  ensures y == X
{
  y := (x+2) / 7;
}