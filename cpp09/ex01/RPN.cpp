#include "RPN.hpp"

#include <cstdlib>
#include <iostream>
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
	std::stack<int> stack;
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

			if (token == "+")
				stack.push(val1 + val2);
			else if (token == "-")
				stack.push(val1 - val2);
			else if (token == "*")
				stack.push(val1 * val2);
			else if (token == "/")
			{
				if (val2 == 0)
				{
					throw std::runtime_error(
						"Error");
				}
				stack.push(val1 / val2);
			}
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