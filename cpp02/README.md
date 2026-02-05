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

also we use the <<<>>operator overload. its outside of the class because for example the std::cout << a the cout is and ostream objecxt not the Fixed one.we could put it inside but we would have to write it other way around which looks meh. 
also on the main we see 42.4219 even tho we put 42.42. this is because fixed point is losing precision. its simply an approximate number not a perfect representation of a decimal number

ex02
-----------
since fixedpointvalue is just an int we can compare the fixed objs just as we to with ints.

pre increment (fixed& operator++(int)) it increases value instantylu and returns the obj itself. its faster because no copy is being made
post increment (fixed operator++(int)) has these steps: 
1. creates copy of the current obj
2.increments the real obj
3.returns the copy (old value)
this si why std::cout<< a++ prints a 0 but the next prints 0.0039.

now the operations.
addition substraction:
-add raw ints
-a*256 + b*256 = (a*b) * 256
-it looks like result.raw = this.raw + other.raw

multiply:
-(a*256)*(b*256) = (a*b) * 65536
the result is scaled bu 2^16 but we need ont the ^8 so we must divide but 256(shift right by 8)
-int*int has a risk of overflow so we cast to long first
- result.raw = ((long)this.raw*other.raw) >> 8

division:
-(a*256)/(b*256) - a/b
scale factors cancel out so we are left w normal int and lose the fractional part.
-we have to multiple a by 256 (shift left by 8) before the division
- result.raw=((long)this.raw << 8) / other.raw

increment:
we have to increment by the smallest representable.
-since the raw value is just an int the smallest change is simple +1 to the raw bits.

i also wanted to handle the division by 0 so i have a check for that 

on the usage of static, i do it to change the function from a method which works on an object to a class function which works by itself.
if i would not use static the function would get a hidden pointer (this) to the obj it was called on. with static we dont need it, the func doesnt know about any specific instance of Fixed it only gets the args a and b that we pass onto it.