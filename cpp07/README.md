ex00
-------------
this is the introduction to templates. these allow us to write a class/function once and the compiler will auto generate the correct version of it no matter what datatype we pass to it.
we have to use :: before the function calls to force our templates usage and not the std::swap min max from algo lib.
this is just mainly syntax practice and logic. we are writing functions that operate on a generic placeholder type (T) insteasd of hardcoded type (int/std::string)
so we have template <typename T>
with this we are just say8ng that the function uses a generic type which we call T/ we will figure out what is T when the function is actually being called.
when in main we call min(2,3) we look at the args we see its intege4rs and we just simple overwrite the min where we replace T with an int. same thing with strings.
we also need to implement these in the hpp file with the logic. with templates we need to see the full implementation as soon as the func call happens to generate the appropiate version of code for the type. if we try in a separate cpp we get undefined ref.
a little bit on the const T&,
we use reference due to the fact that T could be a ginormous obj. by passing the reference we can avoid a slow and heavy copy. we use const because we are just comparing and we dont want to alter

ex01
-------------
with this one we build onto the prev ex, but here we pass functions as params to the templates. we also get a hint by subject to pay attention how to support both const and non const elements.
if we would to write a generic iter template and we would pass an array of ints (int*) and a func to print them (void print(const int&)) the compier would not be able to since the pointer is a non const and the func expects a const.
to fix this we can do 2 overload of the template.

scratch this cpp is actually tilting me. this causes ambiguity. aka confusing compiler on what to use.
ngl i asked chatgpt why it does not work and it said that i shall not  "hardcode UGLY FUNCTION POINTERS AND TRY TO JUGGLE OVERLOADS" im going to crash out being called stupid by ai lmao.
so back to the topic we can just template the func parameter instead of doing the 2 overloads. the compiler will figure.
T deduces the arrays constness and Func deduces the func pointers signature. amazing absolue cinema


ex02
-------------
here we are building a generic data structure from scratch using templates.
we got also a hint in the subj:
new int() vs new int
it states we shall try to compile with int * a = new int(); then display *a
	if we write new int[n] we allocate memory but we dont clean it up and will be filled w garb values.
	if we write new inmt[n]() with the () we force to value init the array. for basic types like ints and floats it forces them to be 0. for class objs like std::string it calls the default constructor which fullfills the requirement to create an array of n elements inited by default.

regarding to the deep copies:
since the class contains a dynamically allocated ptr _elements, a shallow copy would cause 2 array objs to point to the same block of memory. to solve this problem, my copy constructor and assignment operator allocates a new new T[_size]() and manually copy all the elements 1 by 1 with a for loop.

operator [] overloading const vs non const

	T& operator[](unsigned int index): this returns a reference. it allows us to write to the array (myArray[0] = 42;)

	const T& operator[](unsigned int index) const: this returns a const reference. if a function takes your array as a const (void printArray(const Array<int>& arr)), the compiler will only allow us to call const methods. without this second overload we wouldnt be able to read the array elements inside that function

leaks in assignment

in the operator= we haft do delete[] _elements; before allocating the new array. if we assign Array A = Array B, Array A already had memory allocated for its old elements. if we just overwrite the ptr we lose the address of the old memory, creating leak