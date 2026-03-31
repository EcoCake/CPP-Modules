ex00
-------------
here we learn how cpp handles explicit type conversion (casting) between scalar types.

static_cast<type>(value)

this is the workhorse of cpp casting

	we use static_cast when we want to convert between compatible types (like an int to a float, or a char to an int)

	it does compile-time checking. if we try to static_cast a Dog* to a std::string the compiler will refuse to compile

	in this code i parse everything into a double first (to handle the largest possible numbers and decimals) and then i do static_cast<char>(d), static_cast<int>(d), and static_cast<float>(d) inside the print helpers.

static classes (non-instantiable)

the subject asks for a class that contains only a static method and cannot be instantiated by users.

	the ScalarConverter is acting as a utility tool not as an object. a converter doesnt need state or attributes (like a name or grade)

	by making all the OCF constructors and the destructor private if someone writes ScalarConverter obj; in main the compiler will throw an error because main doesnt have access to the private constructor

handling NaN and Inf

	NaN stands for "Not a Number" (ex the result of 0.0 / 0.0)

	Inf stands for Infinity (ex the result of 1.0 / 0.0)

	when we cast a NaN or Inf double to an int or char, the behavior is strictly undefined in cpp (it overflows). we must manually catch this using if (d != d) (a cool trick to check for NaN because NaN is the only value in cpp that does not equal itself) or checking against numeric limits and print "impossible"

issues i had

	the .0f formatting: Ii we type ./convert 42 the float output must be 42.0f and the double must be 42.0. if we just std::cout << 42.0, cpp will drop the .0 and print 42. The static_cast<int>(f) == f check is needed to know when to manually print the .0

	the Character * vs the pointer *: if we pass '*' to the program it might be interpreted by the terminal as a wildcard.(had it on computor not on lapitopi) if we test with * we must run it as ./convert "*" with quotes