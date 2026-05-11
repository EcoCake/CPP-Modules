#include <iostream>

#include "RPN.hpp"

int main(int argc, char** argv)
{
	if (argc != 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}

	RPN calculator;

	try
	{
		int result = calculator.calculate(argv[1]);
		std::cout << result << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;
}

// ./rpn "8 9 * 9 - 9 - 9 - 4 - 1 +"
// # Expected: 42

// ./rpn "7 7 * 7 -"
// # Expected: 42

// ./rpn "1 2 * 2 / 2 * 2 4 - +"
// # Expected: 0

// ./rpn "(1 + 1)"
// # Expected: Error

// # Simple Addition
// ./RPN "3 4 +"
// # Expected: 7

// # Simple Subtraction (Order matters: 4 - 3, NOT 3 - 4)
// ./RPN "4 3 -"
// # Expected: 1

// # Simple Multiplication
// ./RPN "5 5 *"
// # Expected: 25

// # Simple Division (Order matters: 8 / 2, NOT 2 / 8)
// ./RPN "8 2 /"
// # Expected: 4

// # Deep stack: (((1 + 2) * 3) - 4)
// ./RPN "1 2 + 3 * 4 -"
// # Expected: 5

// # Resulting in a negative number: (2 - 5)
// ./RPN "2 5 -"
// # Expected: -3

// # Pushing lots of numbers before evaluating
// ./RPN "2 3 4 * +"
// # Expected: 14  (Because 3*4=12, then 2+12=14)

