/*file    : problem9.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Completes the exp method for it to logically make sense
 */

ghost function exp(n: nat, e: nat): nat
{
  if e == 0 then 1 else n * exp(n, e - 1)
}
method intLog(n: nat, b: nat) returns (k: nat)
  requires n > 0 && b > 1
  ensures exp(b, k) <= n < exp(b, k+1)
{
  var j : nat;
  j := b;
  k := 0;
  while j <= n
    invariant exp(b, k) <= n && exp(b, k+1) == j // This invariant always holds
  {
    j := j * b; // Keep multiplying j with the base and add 1 to the count k
    k := k + 1;
  }
}