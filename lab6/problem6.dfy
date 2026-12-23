/*file    : problem6.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Ensures: z == X while requiring: 2*X - y == 3 || 4*X + y == 42
 */

method exercise6(ghost X: int, y: int) returns (z: int)
  requires 2*X - y == 3 || 4*X + y == 42
  ensures z == X
{
  if (42-y)%4 == 0
  {
    z := (42-y) / 4;
  } else
  {
    z := (3+y) / 2;
  }
}