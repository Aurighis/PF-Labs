/*file    : problem7.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Completes the toProve function to make it logically make sense
 */

ghost function f(n: nat): int
{
  if n == 0 then 1
  else f(n-1) + 3*n*n + 3*n + 1
}

ghost predicate toProve(n: nat)
{
  if n < 1 then f(n) == 1 else f(n) == f(n-1) + 3*n*n + 3*n + 1 // Implement the function f(n) with an if statement
}

method InductionProof(n: nat)
  ensures toProve(n)
{
  var i := 0;
  while i < n
    invariant 0<=i<=n && toProve(i)
  {
    i := i + 1;
  }
}