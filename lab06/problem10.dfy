/*file    : problem10.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Completes the computeF method for it to logically make sense
 */

function f(n: nat): nat {
  if n == 0 then 1
  else if n%2 == 0 then 1 + 2*f(n/2)
  else 2*f(n/2)
}
method computeF(m: nat) returns (a: nat)
  ensures a == f(m)
{
  var x : int;
  var y : nat;

  var k := m;
  x := 1; // Start k at m, x at 1 and y at 0 such that: f(m) = y + x * f(k)
  y := 0;
  while k != 0
    invariant k >= 0 && f(k) * x + y == f(m)
  {
    assert f(k) * x + y == f(m);
    if k % 2 == 0 { // If k % 2 == 0, perform these operations on y and x to obtain y + x * f(k/2)
      assert f(m) == y + x * f(k);
      assert f(m) == y + x * (1 + 2 * f(k/2));
      assert f(m) == y + x + 2*x*f(k/2);
      y := y + x;
      x := x * 2;
      assert f(m) == y + x * f(k/2);
    } else { // Otherwise, perform this operation on x such that: y + x * f(k/2)
      assert f(m) == y + x * f(k);
      assert f(m) == y + x * (2 * f(k/2));
      assert f(m) == y + 2*x * f(k/2);
      x := x * 2;
      assert f(m) == y + x * f(k/2);
    }
    k := k / 2;
    assert f(k) * x + y == f(m);
  }
  a := x + y; // Assign x+y to a
}