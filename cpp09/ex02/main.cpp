#include <iostream>

#include "PmergeMe.hpp"

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;
	}

	PmergeMe sorter;

	try
	{
		sorter.run(argc, argv);
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;
}

// # subject
// ./PmergeMe 3 5 9 7 4
// # Expected: Before: 3 5 9 7 4 / After: 3 4 5 7 9

// ./PmergeMe "-1" "2"
// # Expected: Error

// # 3000 numbers
// ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`

// # 3000 numbers with duplicates
// ./PmergeMe `shuf -r -i 1-100 -n 3000 | tr "\n" " "`

// # 1 and 2 numbers
// ./PmergeMe 42
// # Expected: After: 42

// ./PmergeMe 2 1
// # Expected: After: 1 2

// # duplicates
// ./PmergeMe 5 5 5 1 1 3
// # Expected: After: 1 1 3 5 5 5

// # already sorted / reverse sorted
// ./PmergeMe 1 2 3 4 5 6 7 8 9
// ./PmergeMe 9 8 7 6 5 4 3 2 1
// # Expected: After: 1 2 3 4 5 6 7 8 9

// # numbers in quotes
// ./PmergeMe "3 5" 9 "7 4"
// # Expected: After: 3 4 5 7 9

// # int max
// ./PmergeMe 2147483647 1
// # Expected: After: 1 2147483647

// # Errors
// ./PmergeMe
// ./PmergeMe +3
// ./PmergeMe abc
// ./PmergeMe 1 2 a
// ./PmergeMe 4.2
// ./PmergeMe 0
// ./PmergeMe 5 000 3
// ./PmergeMe 2147483648
// ./PmergeMe 99999999999999999999
// ./PmergeMe ""
// # Expected: Error

// # check that 3000 numbers are really sorted (prints OK)
// ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "` | sed -n 2p | cut -d: -f2 | tr ' ' '\n' | sed '/^$/d' | sort -n -c && echo OK

// # check the comparisons (see README)
// c++ -std=c++98 -Wall -Wextra -Werror test/comparisons.cpp PmergeMe.cpp -o comparisons && ./comparisons
