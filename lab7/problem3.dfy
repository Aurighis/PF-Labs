/*file    : skeleton.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon sep 7 2026*/
/*version : 1.0*/

/*Description:
* Put your description here!
*/


method PeasantMul(a: nat, b: nat) returns (p: nat)
ensures p == a*b
{
  var x := a;
  var y := b;
  p := 0;
  while y > 0
  invariant a*b == p + x*y
  decreases y
  {
    if y % 2 == 0
    {
      x := x*2;
    } else
    {
      p := p + x;
      x := x*2;
    }
    y := y/2;
  }
}