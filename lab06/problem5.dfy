/*file    : problem5.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Ensures: y == X while requiring: x>0 && (x==2*X + 7 || x == 2*X + 2)
 */

method exercise5(x: int, ghost X:int) returns (y: int)
  requires x>0 && (x==2*X + 7 || x == 2*X + 2)
  ensures y == X
{
  var a : int;
  if x%2 == 0
  {
    a := (x-2) / 2;
  } else
  {
    a := (x-7) / 2;
  }
  return a;
}