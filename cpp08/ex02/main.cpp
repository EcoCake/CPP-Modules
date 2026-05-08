#include <iostream>
#include <list>
#include <stack>

#include "MutantStack.hpp"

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
	printHeader("1. subject test (MutantStack)");
	{
		MutantStack<int> mstack;

		mstack.push(5);
		mstack.push(17);
		std::cout << "Top: " << mstack.top() << std::endl;

		mstack.pop();
		std::cout << "Size after pop: " << mstack.size() << std::endl;

		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		mstack.push(0);

		MutantStack<int>::iterator it = mstack.begin();
		MutantStack<int>::iterator ite = mstack.end();

		++it;
		--it;

		std::cout << "iterating through MutantStack:" << std::endl;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}

		// proving it still acts like a normal stack
		std::stack<int> s(mstack);
	}

	printHeader("2. comparison test (std::list)");
	{
		std::list<int> mlist;

		// push_back is the list equivalent of stacks push
		mlist.push_back(5);
		mlist.push_back(17);
		// back is stacks top
		std::cout << "Top: " << mlist.back() << std::endl;

		// pop_back is stacks pop
		mlist.pop_back();
		std::cout << "Size after pop: " << mlist.size() << std::endl;

		mlist.push_back(3);
		mlist.push_back(5);
		mlist.push_back(737);
		mlist.push_back(0);

		std::list<int>::iterator it = mlist.begin();
		std::list<int>::iterator ite = mlist.end();

		++it;
		--it;

		std::cout << "iterating through std::list:" << std::endl;
		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}
	}

	printHeader("3. EXTRA reverse iterator test");
	{
		//we will use the same mstack from the first test
		MutantStack<int> mstack;
		mstack.push(1);
		mstack.push(2);
		mstack.push(3);
		mstack.push(4);
		mstack.push(5);

		std::cout << "Stack (top to bottom): 5, 4, 3, 2, 1" << std::endl;
		std::cout << "Reverse Iterating (bottom to top):" << std::endl;

		MutantStack<int>::reverse_iterator rit = mstack.rbegin();
		MutantStack<int>::reverse_iterator rite = mstack.rend();

		while (rit != rite)
		{
			std::cout << *rit << std::endl;
			++rit;
		}
	}

	printHeader("4. EXTRA const iterator test");
	{
		MutantStack<int> mstack;
		mstack.push(42);
		mstack.push(21);

		//create a strictly const copy of our stack
		const MutantStack<int> const_stack(mstack);

		std::cout << "Iterating through a const stack:" << std::endl;
		MutantStack<int>::const_iterator cit = const_stack.begin();
		MutantStack<int>::const_iterator cite = const_stack.end();

		while (cit != cite)
		{
			std::cout << *cit << std::endl;
			// *cit = 100; if qw uncomment this it will throw a compile error which works as it should
			++cit;
		}
	}

	return 0;
}

// int main()
// {
// MutantStack<int> mstack;
// mstack.push(5);
// mstack.push(17);
// std::cout << mstack.top() << std::endl;
// mstack.pop();
// std::cout << mstack.size() << std::endl;
// mstack.push(3);
// mstack.push(5);
// mstack.push(737);
// //[...]
// mstack.push(0);
// MutantStack<int>::iterator it = mstack.begin();
// MutantStack<int>::iterator ite = mstack.end();
// ++it;
// --it;
// while (it != ite)
// {
// std::cout << *it << std::endl;
// ++it;
// }
// std::stack<int> s(mstack);
// return 0;
// }

/*
If you run it a first time with your MutantStack, and a second time replacing
the MutantStack with, for example, a std::list, the two outputs should be the
same. Of course, when testing another container, update the code below with the
corresponding member functions (push() can become push_back()).
*/