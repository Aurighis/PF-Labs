/*file    : problem1.dfy*/
/*author  : Stella Aurighi (A.Aurighi@student.rug.nl)*/
/*date    : Wed nov 11 2026*/
/*version : 1.0*/

/*Description:
 * This program outputs the missing number from 0-9
 */


include "io.dfy"
method Main()
{
  var input0 := IO.ReadNat(); // Read in all the inputs
  var input1 := IO.ReadNat();
  var input2 := IO.ReadNat();
  var input3 := IO.ReadNat();
  var input4 := IO.ReadNat();
  var input5 := IO.ReadNat();
  var input6 := IO.ReadNat();
  var input7 := IO.ReadNat();
  var input8 := IO.ReadNat();
  var input9 := IO.ReadNat();
  var count := 0;

  while(count < 10) { // For all the numbers 0 through 9
    if !(count == input0 || count == input1 || count == input2 || count == input3 || count == input4 || count == input5 || count == input6 || count == input7 || count == input8 || count == input9) {
      print count; // If the number is not included in the input, print this number!
    }
    count := count + 1;
  }
}