ghost function f(n: nat): int
{
  if n <= 1 then 1-n else 2*f(n-1) + f(n-2)
}

method computeF(n: nat) returns (a: int)
ensures  a == f(n)
{
  var c1 := 1;
  var c2 := 0;
  a := n;
  while a > 1
  invariant 0 <= a <= n
  invariant c1 * f(a) + c2 * f(a+1) == f(n)
  {
    a := a - 1;
    var temp := c1;
    c1 := c2;
    c2 := temp + 2*c2;
  }
  a := c1 * (1-a) + c2 * a;
}