#pragma once

#include <exception>
#include <iostream>

template <typename T>
class Array
{
private:
	T* _elements;
	unsigned int _size;

public:
	Array();
	Array(unsigned int n);
	Array(const Array& other);
	Array& operator=(const Array& other);
	~Array();

//subscript ops

	T& operator[](unsigned int idx);
	const T& operator[](unsigned int idx) const;

//size

	unsigned int size() const;

//exception

	class OutOfBoundsException : public std::exception
	{
		public:
			virtual const char* what() const throw();
	};
};

#include "Array.tpp"