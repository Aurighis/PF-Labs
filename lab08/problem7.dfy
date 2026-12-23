predicate Asc(a: array<int>)
  reads a
{
  forall i,j:: 0 <= i < j < a.Length ==> a[i] <= a[j]
}
method occursInBoth(a: array<int>, b: array<int>) returns (r : bool)
  requires Asc(a) && Asc(b)
  ensures r == (exists i,j:: 0 <= i < a.Length && 0 <= j < b.Length && a[i]==b[j])
{
  var i := 0;
  var j := 0;
  while i < a.Length && j < b.Length
  invariant 0 <= i <= a.Length
  invariant 0 <= j <= b.Length
  invariant forall x,y:: (0 <= x < i && 0 <= y < b.Length) ==> a[x] != b[y]
  invariant forall x,y:: (0 <= x < a.Length && 0 <= y < j) ==> a[x] != b[y]
  decreases a.Length - i + b.Length - j
  {
    if a[i] == b[j]
    {
        return true;
    }
    if a[i] > b[j]
    {
        j := j + 1;
    } else
    {
        i := i + 1;
    }
  }
  r := false;
}