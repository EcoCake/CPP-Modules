#include <cstdlib>
#include <ctime>
#include <iostream>

#include "A.hpp"
#include "B.hpp"
#include "Base.hpp"
#include "C.hpp"

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}

//generate
Base* generate(void)
{
	//random number between 0 and 2
	int random = std::rand() % 3;

	if (random == 0)
	{
		std::cout << "Generated: A" << std::endl;
		return new A();
	}
	else if (random == 1)
	{
		std::cout << "Generated: B" << std::endl;
		return new B();
	}
	else
	{
		std::cout << "Generated: C" << std::endl;
		return new C();
	}
}

//identify (ptr)
void identify(Base* p)
{
	//dynamic_cast returns NULL if the cast fails
	if (dynamic_cast<A*>(p))
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B*>(p))
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C*>(p))
		std::cout << "C" << std::endl;
	else
		std::cout << "Unknown type" << std::endl;
}

//identify (reference)
void identify(Base& p)
{
	//references cannot be NULL, if dynamic_cast fails on a reference
	//it throws a std::bad_cast exception. we also hafta catch it
	try
	{
		(void)dynamic_cast<A&>(p);
		std::cout << "A" << std::endl;
		return;
	}
	catch (...)
	{
	}	//catch any exception silently

	try
	{
		(void)dynamic_cast<B&>(p);
		std::cout << "B" << std::endl;
		return;
	}
	catch (...)
	{
	}

	try
	{
		(void)dynamic_cast<C&>(p);
		std::cout << "C" << std::endl;
		return;
	}
	catch (...)
	{
	}

	std::cout << "Unknown type" << std::endl;
}


int main()
{
	//seed the random number generator
	std::srand(std::time(NULL));

	printHeader("TESTING REAL TYPE IDENTIFICATION");

	for (int i = 0; i < 5; i++)
	{
		std::cout << "\n--- Test " << i + 1 << " ---" << std::endl;

		Base* instance = generate();

		std::cout << "Identify via pointer:   ";
		identify(instance);

		std::cout << "Identify via reference: ";
		identify(*instance); //dereference the ptr to pass as ref

		delete instance;
	}

	return 0;
}