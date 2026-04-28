#pragma once

// we dont have to link it to the hpp because its alr at the bottom of the hpp

//def constr
template <typename T>
Array<T>::Array() : _elements(NULL), _size(0)
{
}

//param const
template <typename T>
Array<T>::Array(unsigned int n) : _size(n)
{
	_elements = new T[n]();
}

//copy const
template <typename T>
Array<T>::Array(const Array<T>& other) : _size(other._size)
{
	_elements = new T[_size]();
	for (unsigned int i = 0; i < _size; i++)
	{
		_elements[i] = other._elements[i];
	}
}

//assign op
template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& other)
{
	if (this != &other)
	{
		delete[] _elements;

		_size = other._size;
		_elements = new T[_size]();
		for (unsigned int i = 0; i < _size; i++)
		{
			_elements[i] = other._elements[i];
		}
	}
	return *this;
}

//destr
template <typename T>
Array<T>::~Array()
{
	delete[] _elements;
}

// subscript (nonconst)
template <typename T>
T& Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
	{
		throw OutOfBoundsException();
	}
	return _elements[index];
}

//subscript(const)
template <typename T>
const T& Array<T>::operator[](unsigned int index) const
{
	if (index >= _size)
	{
		throw OutOfBoundsException();
	}
	return _elements[index];
}

//size func
template <typename T>
unsigned int Array<T>::size() const
{
	return _size;
}

//exception
template <typename T>
const char* Array<T>::OutOfBoundsException::what() const throw()
{
	return "Error: Index out of bounds!";
}
