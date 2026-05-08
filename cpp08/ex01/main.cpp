#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

#include "Span.hpp"


void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}

int main()
{
	std::srand(std::time(NULL));

	printHeader("school test");

	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;//2
	std::cout << sp.longestSpan() << std::endl;//14

	printHeader("exception test");

	Span emptySpan(1);
	emptySpan.addNumber(42);

	try
	{
		emptySpan.addNumber(100); //should throw max size is 1
	}
	catch (const std::exception& e)
	{
		std::cerr << "Caught: " << e.what() << std::endl;
	}

	try
	{
		emptySpan.longestSpan(); //should throw only 1 element
	}
	catch (const std::exception& e)
	{
		std::cerr << "Caught: " << e.what() << std::endl;
	}


	printHeader("giga range test(100000 elements)");

	Span gigaSpan(100000);
	std::vector<int> gigaVector;

	for (int i = 0; i < 100000; i++)
	{
		gigaVector.push_back(std::rand());
	}

	try
	{
		std::cout << "adding 100000 numbers in one call using iterators"
				  << std::endl;
		//using generic template function
		gigaSpan.addNumbers(gigaVector.begin(), gigaVector.end());

		std::cout << "Shortest span in 100,000 numbers: "
				  << gigaSpan.shortestSpan() << std::endl;
		std::cout << "Longest span in 100,000 numbers:  "
				  << gigaSpan.longestSpan() << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Caught: " << e.what() << std::endl;
	}

	return 0;
}