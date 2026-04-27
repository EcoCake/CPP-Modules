#include <iostream>
#include <string>

#include "iter.hpp"

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}


//helper to pass iter
//function that modifies the element(non const)
template <typename T>
void increment(T& x)
{
	x++;
}

// function that only reads(const)
template <typename T>
void printElement(const T& x)
{
	std::cout << x << " ";
}

//standard nontemplated function
void printString(const std::string& str)
{
	std::cout << str << " ";
}

int main()
{
	printHeader("TESTING ARRAY OF INTS(MUTABLE)");
	int intArray[] = {1, 2, 3, 4, 5};
	size_t intLen = sizeof(intArray) / sizeof(intArray[0]);

	std::cout << "Original: ";
	//instantiated function template passed
	::iter(intArray, intLen, printElement<int>);
	std::cout << std::endl;

	std::cout << "Incrementing" << std::endl;
	::iter(intArray, intLen, increment<int>);

	std::cout << "Modified: ";
	::iter(intArray, intLen, printElement<int>);
	std::cout << std::endl;

	printHeader("TESTING ARRAY OF STRINGS");
	std::string strArray[] = {"Hello", "67", "World"};
	size_t strLen = sizeof(strArray) / sizeof(strArray[0]);

	::iter(strArray, strLen, printString);
	std::cout << std::endl;

	printHeader("TESTING CONST ARRAY(READONLY)");
	const double doubleArray[] = {3.14, 2.71, 1.61};
	size_t doubleLen = sizeof(doubleArray) / sizeof(doubleArray[0]);

	//we cant use increment here the compiler would block it
	::iter(doubleArray, doubleLen, printElement<double>);
	std::cout << std::endl;

	return 0;
}