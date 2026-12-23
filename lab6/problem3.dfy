/*file    : problem3.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Ensures that y>=1 && (y==x || y == 1 - x)
 */

method exercise3(x: int) returns (y: int)
  ensures y>=1 && (y==x || y == 1 - x)
{
  var a : int;
  if x <= 0 // Use an if statement because there's an || in the ensures statement.
  {
    a := 1 - x;
  } else
  {
    a := x;
  }
  return a;
}