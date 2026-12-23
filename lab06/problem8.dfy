/*file    : problem8.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * Completes the toProve method to make it make logically make sense
 */

ghost function f(n: nat): int
{
  if n <= 1 then n
  else 4*(f(n-1) - f(n-2))
}
ghost function Pow(x: nat, y: nat): nat
{
  if y == 0 then 1
  else x*Pow(x, y-1)
}
ghost predicate toProve(n: nat)
{
  if n == 0 then f(n) == 0 // Translate the f(n) function with if statements
  else if n == 1 then f(n) == 1
  else f(n) == 4 * (f(n-1) - f(n-2))
}
method InductionProof(n: nat)
  requires n >= 1
  ensures toProve(n)
{
  var i := 1;
  while i < n
    invariant 1<=i<=n && toProve(i)
  {
    i := i + 1;
  }
}