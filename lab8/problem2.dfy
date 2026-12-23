function max(x: int, y: int): int
{
  if x >= y then x else y
}

method PairProduct(a: array<int>, w: int) returns (b: bool)
  requires a.Length >= 1
  requires forall i :: 0 <= i < a.Length ==> a[i] >= 0
  ensures b <==> (exists i, j :: 0 <= i < j < a.Length && a[i]*a[j] >= w)
{
    if a.Length < 2
    {
        return false;
    }
    var max := 0;
    var index := 1;
    b := false;
    while index < a.Length && !b
    invariant 0 <= max < index <= a.Length
    invariant b <==> (exists i, j :: 0 <= i < j < index && a[i]*a[j] >= w)
    invariant forall i:: 0 <= i < index ==> a[i] <= a[max]
    decreases a.Length - index
    {
        b := b || (a[index] * a[max] >= w);
        if a[index] >= a[max]
        {
            max := index;
        }
        index := index + 1;
    }
}