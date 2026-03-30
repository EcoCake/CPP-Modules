#include "Bureaucrat.hpp"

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
	printHeader("Valid Bureaucrat Test");
	try
	{
		Bureaucrat bobby("Bobby", 50);
		std::cout << bobby << std::endl;
		bobby.incrementGrade();
		std::cout << "After increment: " << bobby << std::endl;
		bobby.decrementGrade();
		std::cout << "After decrement: " << bobby << std::endl;
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	printHeader("Too High Test (Constructor)");
	try
	{
		Bureaucrat dean("Dean", 0);//0 is too high (1 is max)
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	printHeader("Grade Too Low Test (Constructor)");
	try
	{
		Bureaucrat sam("Sam", 151);//151 is too low (150 is min)
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	printHeader("Increment Out of Bounds Test");
	try
	{
		Bureaucrat cass("Cass", 1);
		std::cout << cass << std::endl;
		cass.incrementGrade();//this should throw!
		std::cout << "This line will never print." << std::endl;
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	printHeader("Decrement Out of Bounds Test");
	try
	{
		Bureaucrat gabriel("Gabriel", 150);
		std::cout << gabriel << std::endl;
		gabriel.decrementGrade();//this should throw!
		std::cout << "This line will never print either." << std::endl;
	}
	catch (std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}