#include "RPN.hpp"

#include <climits>
#include <cstdlib>
#include <iostream>
#include <list>
#include <sstream>
#include <stack>
#include <stdexcept>


RPN::RPN()
{
}

RPN::RPN(const RPN& other)
{
	(void)other;
}

RPN& RPN::operator=(const RPN& other)
{
	(void)other;
	return *this;
}

RPN::~RPN()
{
}

int RPN::calculate(const std::string& expression) const
{
	//stack defaults to a deque underneath, ex02 needs deque so use a list here
	std::stack<int, std::list<int> > stack;
	std::istringstream iss(expression);
	std::string token;

	// extract elements separated by spaces
	while (iss >> token)
	{
		//if its <10
		if (token.length() == 1 && std::isdigit(token[0]))
		{
			stack.push(token[0] - '0');
		}
		//if op
		else if (token == "+" || token == "-" || token == "*" || token == "/")
		{
			//op needs 2 number hihihaha
			if (stack.size() < 2)
			{
				throw std::runtime_error("Error");
			}

			//pop order importance, the first one popped is the seconsd operand
			int val2 = stack.top();
			stack.pop();

			int val1 = stack.top();
			stack.pop();

			//we do the math in a long so int * int cant overflow, then check if it still fits an int
			long result = 0;
			if (token == "+")
				result = static_cast<long>(val1) + val2;
			else if (token == "-")
				result = static_cast<long>(val1) - val2;
			else if (token == "*")
				result = static_cast<long>(val1) * val2;
			else if (token == "/")
			{
				if (val2 == 0)
				{
					throw std::runtime_error(
						"Error");
				}
				result = static_cast<long>(val1) / val2;
			}

			//too big for an int -> error instead of a garbage number
			if (result > INT_MAX || result < INT_MIN)
				throw std::runtime_error("Error");
			stack.push(static_cast<int>(result));
		}
		// any other char error
		else
			throw std::runtime_error("Error");
	}

	// after the entire string is processed the stack hafta contain only one number which is the result
	if (stack.size() != 1)
		throw std::runtime_error("Error");

	return stack.top();
}