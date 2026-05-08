#include <iostream>
#include <list>
#include <vector>

#include "easyfind.hpp"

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
	printHeader("Testing w std::vector");

	std::vector<int> vec;
	vec.push_back(10);
	vec.push_back(20);
	vec.push_back(30);
	vec.push_back(40);

	try
	{
		std::cout << "Searching for 30 in vector... ";
		std::vector<int>::iterator it = easyfind(vec, 30);
		std::cout << "Found: " << *it << std::endl;

		std::cout << "Searching for 99 in vector... ";
		it = easyfind(vec, 99);	 // this should throw
		std::cout << "Found: " << *it << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	printHeader("Testing w std::list");

	std::list<int> lst;
	lst.push_back(100);
	lst.push_back(200);
	lst.push_back(300);

	try
	{
		std::cout << "Searching for 200 in list... ";
		std::list<int>::iterator it = easyfind(lst, 200);
		std::cout << "Found: " << *it << std::endl;

		std::cout << "Searching for 42 in list... ";
		it = easyfind(lst, 42);	 // this should throw!
		std::cout << "Found: " << *it << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}