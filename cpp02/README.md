study stuff from the links in subject
-----------
generally we use float numbers but fixed point is esentially a trick to store the fractions using regular integers. ints are faster than floats in the cpu. its used mostly n games graphics and audio.
so for example 1101 would be 13. with fixed point we take the same bits but we can put a dot in the middle. this means that everything after the dot becomes a half, quarter an eights.
so fo eg. 11.01 the left is normal int math so it would equal to 2+1 which is 3
the right side is 01 so 0* 0,5 and 0.25*1 so our total would come to 3.25
1101 is an int and 11.01 as a fixed point its the same data, just interpreted differently.

ex00
-----------
from now on we need to use the orthodox canonical form which means each class have 4 methods explicitly defined.
a default constructor: Fixed() to create an empty object

a copy constructor: Fixed(const Fixed& other) to create a new obj by copying and existing one

a copy assignment operator: Fixed& operator=(const Fixed& other) to update an already existing obj with values from aother

lastly a destructor: ~Fixed() for the cleanup

the static const int is for the fractional bits always 8
we have to pay attention to the copy assignment op it has a specific pattern:
1.check for self assingment (if (this!= &other))
2.copy value
3.return *this

ex01
-----------
okay on this one we actually make this class functional by implementing the conversion betweent ints floats and fixedpoint numbers.
we are going to use bitshifting. we have 8 fractional bits which means number 1 is stored as 1 * 2^8 = 256. the scale factor is 256 or 1 << 8

1.int to fixed: we need to move the int bits to the left to make room for the fractional part. we do this like this: int_value << 8

2.float to fixed: floats are not really bit shiftable. i have to multiply it by the scale factor to move the decimal point and then round it to the closest whole number. the subjeect allows roundf so we use it as such: roundf(floatvalude * 256)

3.fixed to int: we reverse it to get rid of the fraction. fixedvalue >> 8

4.fixed to float: here i divide by the scale factor to get the decimal back fixedvalude / 256.0f
