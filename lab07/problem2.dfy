/*file    : skeleton.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Mon sep 7 2026*/
/*version : 1.0*/

/*Description:
* Put your description here!
*/


method DivisibleBy3(n: nat) returns (res: bool)
ensures res == (n%3 == 0)
{
  var x, sum := n, 0;
  while x > 0
  invariant x >= 0 && n%3 == (sum+x)%3
  decreases x
  { // 12, sum = 2, x == 1
    sum := sum + x%10;
    x := x/10;
  }
  res := (sum%3 == 0);
}