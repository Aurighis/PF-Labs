include "io.dfy"

ghost function f(n: nat): int
{
  if n == 0 then 1
  else if n == 1 then 1
  else if n % 2 == 0 then f(n/2) - f(n/2 - 1)
  else f(n/2) + n/2
}

method computeF(m: nat) returns (x: int)
  ensures x == f(m)
{
  var n := m;
  var a := 1;
  var b := 0;
  var c := 0;

  while n > 0
    invariant n >= 0
    invariant f(m) == a * f(n) + b * f(n+1) + c
    decreases n
  {
    var j := n/2;
    var k := (n - 1) / 2;
    if n % 2 == 0
    {
      a,b,c := -a,a+b,c+b*j;
    } else
    {
      a,b,c := a-b,b,c+a*j;
    }
    n := k;
  }
  x := a + b + c;
}

method Main()
{
  var n: int := 0;
  while n < 20
  {
    var fn := computeF(n);
    print "fusc(", n, ")=", fn, ".\n";
    n := n + 1;
  }
}