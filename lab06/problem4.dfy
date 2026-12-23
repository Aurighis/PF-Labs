/*file    : problem4.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Ensures that: y>0 && (y==2*x + 1 || y == -2*x)
 */

method exercise4(x: int) returns (y: int)
  ensures y>0 && (y==2*x + 1 || y == -2*x)
{
  var a : int;
  if x < 0
  {
    a := -2*x;
  } else
  {
    a := 2*x + 1;
  }
  return a;
}