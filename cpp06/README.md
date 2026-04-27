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


ex01
-------------
ere we got a new cast : reinterpret_cast
in cpp static cast is safe converts between related types like int to float but the compiler wil refuse to do static on weird shi, like memory address(ptr) to an int. we tell the compiler with this to pretend that the bits are just an int. its esentially an override switch
its not as safe a static cast for the following reason. the compiler just takes the binary bits of a variable and "pretends" its smth else and does absolute 0 conversion logic
as far as i seen it should not be used unless necessary (casting ptr to int/ int to ptr)

on uintprt_t:
its an unsigned int type
its guaranteed to be the same size as a ptr on the computers architecture
on a 32 bit system its 32 bits aka 4 bytes
on 64 its 64 bits aka 8 bytes
if we used a normal unsigned int to hold a ptr on 64bit system we would lose half of the memory address and the program would crash when we triedx to deserialize it/

ex02
-------------
at last we have dynamic_cast/
while the prev 2 are compile time,, dynamic happens on runtime.
esentially what we do is we ask to cast a generic Base ptr to a specfic A ptr. if the object is infact an A in memory we succeed if not then we fail safely.
the catch here is how we handle the fail. ptr return null and references throw and exception

in base hpp the subject states we only need a public virtual destructor, and its because tje dynamic cast only works on polymorphic classes(this also generates are needed vtable that we need to read)

unlike the prev 2 casts this one check the vtable of the object at runtime to see if the cast is safe and correct.

pointer cast(Base* -> A*):
	ff the object is an A it returns a valid pointer to it

	If the object is not an A it returns NULL.

reference cast(Base& -> A&):

	in cpp references can never be NULL, a reference must always point to a valid object

	this means  that dynamic_cast cannot return NULL to flag a failure, instead we throw a std::bad_cast exception.

	the subject forbids using ptr inside the reference function (so we cant just take the address &p and reuse the ptr logic) i just simply use try / catch blocks to test the cast. if the cast succeeds it prints the letter and returns. if it fails, it falls into the catch(...) block (which ignores the error) and moves on to test the next type.

i dug a bit and checked but typeinfo is available in cpp98. its kinda dumb imo but i understand that this ex would be a 1 liner pretty much if we could use it
the <typeinfo> header gives typeid() operator. if we coult use it we couldve just do
std::cout << typeid(p).name() << std::endl; 
to print the class name instantly

