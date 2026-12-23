/*file    : skeleton.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon sep 7 2026*/
/*version : 1.0*/

/*Description:
* Put your description here!
*/


method terminationPuzzle(a: nat, b: nat, c: nat) returns (x: nat, y: nat, z: nat)
ensures x == y == z == 0
{
  x, y, z := a, b, c;
  while x > 0 || y > 0 || z > 0
    invariant x >= 0 && y >= 0 && z >= 0
    decreases x, y, z
  {
    if x > 0 {
      y := y + x - 1;
      x := x - 1;
    } else if y > 0 {
      y := y - 1;
      z := z + 1;
    } else {
      z := z - 1;
    }
  }
}