#pragma once

#include <algorithm>
#include <exception>
#include <iterator>
#include <vector>

class Span
{
private:
	unsigned int _maxSize;
	std::vector<int> _numbers;

public:
	//ocf
	Span();
	Span(unsigned int N);
	Span(const Span& other);
	Span& operator=(const Span& other);
	~Span();

	//functionality
	void addNumber(int number);
	int shortestSpan() const;
	int longestSpan() const;

	//adding a range of numbers using iterators
	template <typename Iterator>
	void addNumbers(Iterator begin, Iterator end)
	{
		//calculate how many elements we are trying to add
		unsigned int distance = std::distance(begin, end);

		if (_numbers.size() + distance > _maxSize)
		{
			throw FullSpanException();
		}
		//vectors insert method is optimized for adding ranges
		_numbers.insert(_numbers.end(), begin, end);
	}

	class FullSpanException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};

	class NotEnoughElementsException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};
};
