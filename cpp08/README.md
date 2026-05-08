ex00
-------------
this is the intro for C++ Standard Template Library (STL): Containers, Algorithms, and Iterators. we are writing a generic function that bridges them together.

1. what is an iterator? (typename T::iterator)

in C if we wanted to loop through an array, we used an integer index (arr[i]) or a raw ptr (*ptr)
in C++ because different containers store memory differently (ex. a vector is continuous memory but a list is scattered nodes) standard idx looping doesnt always work

	iterators are advanced smart pointers designed specifically to move through containers

	no matter what container we use container.begin() gives us an iterator pointing to the first element and container.end() gives us an iterator pointing to one space past the last element

	we move them fwd with ++ and access the data inside them by dereferencing them with *it

2. the typename keyword

typename T::iterator easyfind(...)

	why is typename there? why not just T::iterator?

	because T is a template parameter the compiler doesnt know what T is yet. it could be a class and iterator could be a static var inside that class.

	by putting typename in front we are promising the compiler that iterator is data type belonging to T and it not a static var. if we forget typename here the code will fail to compile.

3. the <algorithm> lib

the subject strictly says to use algorithms whenever possible

	i use std::find(start, end, value)

	this algo is optimized, it loops from the start iterator to the end iterator looking for value

	if it finds the value it returns the iterator pointing exactly to it

	if it reaches the end and finds nothing it returns the end iterator. this is why our check is if (it == container.end()) throw NotFoundException();



ex01
-------------
1. std::min_element and std::max_element

for the longestSpan() we need the absolute largest and absolute smallest numbers in the container

instead of writing a manual for loop the STL provides std::min_element and std::max_element
these algorithms run in O(N) time they only traverse the vector once
important: they return iterators pointing to the elements not the values themselves so we must dereference them to get the actual int value

2. calculating the shortest span

we sort the vector first using std::sort. this takes O(N \log N) time
once sorted the numbers closest to each other are guaranteed to be next to eachother. we only need to write a single loop checking sorted[i+1] - sorted[i]to find the smallest gap
const correctness: since shortestSpan() const promises not to modify the object we make a copy of the _numbers vector (std::vector<int> sortedNumbers = _numbers;) and sort the copy

3. adding elements with an iterator range

The subject says: "Making thousands of calls to addNumber() is so annoying."

we solved this by creating template <typename Iterator> void addNumbers(Iterator begin, Iterator end)
std::distance(begin, end) calculates how many elements are in the range so we can check if they will fit inside _maxSize
_numbers.insert(_numbers.end(), begin, end) is a fast STL method that appends an entire range of iterators into a vector in a single operation

4. the giga range test (100000 elements)

at first seeing a shortest span of 0 might look weird but it is actually mathematically correct
	when we generate 100000 random numbers the probability of generating the exact same number twice is pretty damn high (take a look at the birthday paradox) if we have a duplicate number in our vector the shortest distance between them is 0

	the longest span is in the billions. 2147483647 is the maximum value of a 32bit int. when we generate 100000 numbers we are almost guaranteed to randomly pick a number very close to 0 and a number very close to the absolute maximum limit. substracting them gives us that massive billion number

ex02
-------------
here we learn how Container Adaptors work in the C++ STL.

1. what is a Container Adaptor?

std::vector and std::list are standard containers they handle their own memory and nodes
std::stack and std::queue are adaptors they dont handle memory themselves. instead they act as a "wrapper" around an existing container (by default std::deque) restricting the users access to only allow push() and pop()

2. the protected member c

when we open the official source code for <stack> it looks something like this:

template<class T, class Container = std::deque<T>>
class stack {
protected:
	Container c; // this is the actual deque holding our data
public:
	void push(const T& val) { c.push_back(val); }
	void pop() { c.pop_back(); }
	//no begin() or end() provided
};

becaus the underlying container is marked protected and is named c any class that inherits from std::stack can access this->c

3. using typename for Typedefs

in the header i wrote:
typedef typename Container::iterator iterator;

	just like in ex00 the typename keyword is mandatory here
	since iterator is a dependent type of the template param and the cpp standard requires the typename keyword to resolve the compiler ambiguity

	container is a template param the compiler doesnt know what container actually is yet

	by using typename we promise the compiler that whatever container turns out to be it will definitely have a data type inside it called iterator. we then alias that to the simple word iterator so we can easily declare MutantStack<int>::iterator it; in main.cpp

4. regarding the extra reverse and const reverse iterators

	technically we are not required its just an extra i added in.

	if we were to build an iterator from scratch it would be a pain in the ass to make a reverse iterator. but since MutantStack is just stealing from the deque the deque is doing the math already. its just 4 extra lines to expose them. with this we can look backwards simply with ++ ops

	this loops from the top of the stack down to the bottom:

	for (MutantStack<int>::reverse_iterator it = mstack.rbegin(); it != mstack.rend(); ++it)
	{
	std::cout << *it << std::endl;
	}

	we use in reverse iterator loop ++rit even though we move backwards. it is designed to reverse the logical direction of the container.
	rbegin() point to the bottom of the stack and calling ++ on a rev it logicallu moves it fwd in its own reverse path. towards the top.
