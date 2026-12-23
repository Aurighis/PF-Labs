ghost function g(n: nat): int
{
  if n < 2 then n
  else n*g(n-1) + (n+1)*g(n-2)
}
method problem5(n: nat) returns (r: int)
  ensures r == g(n)
{
  var k := 2;
  var x := 1;
  var y := 0;
  if n < 2
  {
    return n;
  }
  while k < n
  invariant 2 <= k <= n && x == g(k-1) && y == g(k-2)
  {
    var newX := k*x + (k+1)*y;
    y := x;
    x := newX;
    k := k + 1; // PRE: x == g(k-1) && y == g(k-2), POST: x == g(k-2) && y == g(k-3)
  }
  r := k*x + (k+1)*y;
}

ghost function f(n: int) : int
{
    if n < 2 then n
    else if n % 2 == 0
        then 2*f(n/2) + n
        else 3*f((n+1)/2) + n
}

method problem6(n: int) returns (r: int)
    requires n > 0
    ensures r == f(n)
{
    var k := n;
    var x, y, z := 1,0,0;
    while k > 1
        invariant 1 <= k <= n && f(n) == x*f(k) + y*f(k+1) + z
    {
        z := k*x + k*y + y + z;
        if k % 2 == 0
        {
            // j == k/2
            // f(k) == 2 * f(j) + k
            // f(k+1) == 3*f(j+1) + (k+1)
            // f(n) == x * (2 * f(j) + k) + y * (3 * f(j+1) + (k+1)) + z
            // f(n) == 2xf(j) + kx + 3yf(j+1) + ky + y + z
            x, y := 2*x, 3*y;
        } else
        {
            // j == k/2
            // f(k) == 3*f(j+1) + k
            // f(k+1) == 2 * f(j+1) + (k+1)
            // f(n) == x * (3*f(j+1) + k) + y * (2* f(j+1) + (k+1)) + z
            // f(n) == 3xf(j+1) + kx + 2yf(j+1) + ky + y + z
            // f(n) == (3x + 2y)f(j+1) + kx + ky + y + z
            x, y := 0, 3*x + 2*y;
        }

        k := k/2;
    }
    // r == f(n) == x*f(k) + y*f(k+1) + z
    // r == x*f(1) + y*f(2) + z
    // r == x*1 + y*4 + z
    r := x + y * 4 + z;
}

method problem3(n: int) returns (a: int, b: int)
  ensures -1 <= b <= 1 && n == 3*a + b
{
  a := (n+1) / 3;
  b := (n+1) % 3;
  b := b - 1;
}

method problem4 (a: int, b: int, c: int) returns (x: int, y: int, z: int)
  requires 2 <= a <= b
  ensures 0 <= x < 2 && 0 <= y < 3 && x + 2*y + 5*z == a + 2*b + 5*c
{
  x, y, z := a, b, c;
  while x >= 2 || y >= 3
    invariant x + 2*y + 5*z == a + 2*b + 5*c
    decreases x + y
  {
    if x >= 2
    {
      x := x - 2;  
      y := y + 1;
    }
    if y >= 3 {
      y := y - 3;
      z := z + 1;
      x := x + 1;
    }
  }
}