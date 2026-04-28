#include <cstdlib>
#include <iostream>

#include "Array.hpp"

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
	printHeader("TESTING EMPTY ARRAY");
	Array<int> empty;
	std::cout << "Empty array size: " << empty.size() << std::endl;
	try
	{
		std::cout << "Trying to access empty[0]" << std::endl;
		empty[0] = 42;	//should throw
	}
	catch (std::exception& e)
	{
		std::cerr << "Caught exception: " << e.what() << std::endl;
	}

	printHeader("TESTING PARAMETERIZED ARRAY");
	Array<int> numbers(5);
	std::cout << "Numbers array size: " << numbers.size() << std::endl;

	//populate the array
	for (unsigned int i = 0; i < numbers.size(); i++)
	{
		numbers[i] = i * 10;
		std::cout << "numbers[" << i << "] = " << numbers[i] << std::endl;
	}

	printHeader("TESTING DEEP COPY CONSTRUCTOR");
	Array<int> copyNumbers(numbers);
	std::cout << "Modifying copyNumbers[0] to 999" << std::endl;
	copyNumbers[0] = 999;

	std::cout << "numbers[0] (original): " << numbers[0] << " (should remain 0)"
			  << std::endl;
	std::cout << "copyNumbers[0] (copy): " << copyNumbers[0]
			  << " (should be 999)" << std::endl;

	printHeader("TESTING ASSINGMENT OP");
	Array<int> assignedNumbers;
	assignedNumbers = numbers; //deep copy via assignment
	std::cout << "Modifying assignedNumbers[1] to 888" << std::endl;
	assignedNumbers[1] = 888;

	std::cout << "numbers[1] (original): " << numbers[1]
			  << " (should remain 10)" << std::endl;
	std::cout << "assignedNumbers[1]:    " << assignedNumbers[1]
			  << " (should be 888)" << std::endl;

	printHeader("TESTING OUT OF BOUNDS");
	try
	{
		std::cout << "Trying to access numbers[10]" << std::endl;
		numbers[10] = 42; //idx 10 is out of bounds for size 5
	}
	catch (std::exception& e)
	{
		std::cerr << "Caught exception: " << e.what() << std::endl;
	}

	printHeader("TESTING CONST ARRAY");
	const Array<int> constNumbers(numbers);
	std::cout << "constNumbers[2] = " << constNumbers[2]
			  << " (Reading is allowed)" << std::endl;
	// constNumbers[2] = 42; //if uncommented it will not compile which is as it should be

	printHeader("TESTING STRING ARRAY");
	Array<std::string> strings(3);
	strings[0] = "Hello";
	strings[1] = "69";
	strings[2] = "World";
	for (unsigned int i = 0; i < strings.size(); i++)
	{
		std::cout << "strings[" << i << "] = " << strings[i] << std::endl;
	}

	return 0;
}

//========================SCHOOLS MAIN=========================

// #define MAX_VAL 750
// int main(int, char**)
// {
// 	Array<int> numbers(MAX_VAL);
// 	int* mirror = new int[MAX_VAL];
// 	srand(time(NULL));
// 	for (int i = 0; i < MAX_VAL; i++)
// 	{
// 		const int value = rand();
// 		numbers[i] = value;
// 		mirror[i] = value;
// 	}
// 	// SCOPE
// 	{
// 		Array<int> tmp = numbers;
// 		Array<int> test(tmp);
// 	}

// 	for (int i = 0; i < MAX_VAL; i++)
// 	{
// 		if (mirror[i] != numbers[i])
// 		{
// 			std::cerr << "didn't save the same value!!" << std::endl;
// 			return 1;
// 		}
// 	}
// 	try
// 	{
// 		numbers[-2] = 0;
// 	}
// 	catch (const std::exception& e)
// 	{
// 		std::cerr << e.what() << '\n';
// 	}
// 	try
// 	{
// 		numbers[MAX_VAL] = 0;
// 	}
// 	catch (const std::exception& e)
// 	{
// 		std::cerr << e.what() << '\n';
// 	}

// 	for (int i = 0; i < MAX_VAL; i++)
// 	{
// 		numbers[i] = rand();
// 	}
// 	delete[] mirror;
// 	return 0;
// }