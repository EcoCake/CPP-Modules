#include "Span.hpp"
#include <iostream>

Span::Span() : _maxSize(0)
{
}

Span::Span(unsigned int N) : _maxSize(N)
{
}

Span::Span(const Span& other)
	: _maxSize(other._maxSize), _numbers(other._numbers)
{
}

Span& Span::operator=(const Span& other)
{
	if (this != &other)
	{
		this->_maxSize = other._maxSize;
		this->_numbers = other._numbers;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
	{
		throw FullSpanException();
	}
	_numbers.push_back(number);
}

int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw NotEnoughElementsException();
	//the longest span is the max element minus the min element
	//std::max_element and std::min_element return iterators so we hafta dereference the,
	int min = *std::min_element(_numbers.begin(), _numbers.end());
	int max = *std::max_element(_numbers.begin(), _numbers.end());

	return max - min;
}


int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
	{
		throw NotEnoughElementsException();
	}

	//create a copy of the vector so we dont modify the og order
	std::vector<int> sortedNumbers = _numbers;
	std::sort(sortedNumbers.begin(), sortedNumbers.end());

	//init the minimum diff with the first two elements
	int min_diff = sortedNumbers[1] - sortedNumbers[0];

	//loop through adjacent elements to find the absolute shortest distance
	for (size_t i = 1; i < sortedNumbers.size() - 1; i++)
	{
		int diff = sortedNumbers[i + 1] - sortedNumbers[i];
		if (diff < min_diff)
			min_diff = diff;
	}

	return min_diff;
}


const char* Span::FullSpanException::what() const throw()
{
	return "Error: Span is full. Cannot add more numbers";
}

const char* Span::NotEnoughElementsException::what() const throw()
{
	return "Error: Not enough elements to calculate a span";
}