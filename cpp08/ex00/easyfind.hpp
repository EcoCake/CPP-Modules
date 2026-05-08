#pragma once

#include <algorithm> //std::find
#include <exception>

class NotFoundException : public std::exception
{
public:
	virtual const char* what() const throw()
	{
		return "Error: Value not found in the container";
	}
};

// easy find non const

template <typename T>
typename T::iterator easyfind(T& container, int val)
{
	// std::find searches from the beginning to end of the copntainer, it
	// returns and iterator pointing to the element if we find it or
	// container.end() if it reaches the end withput finding it.
	typename T::iterator it =
		std::find(container.begin(), container.end(), val);

	if (it == container.end())
		throw NotFoundException();

	return it;
}

// easyfind const
// we provide a const overload so it works on read only container

template <typename T>
typename T::const_iterator easyfind(const T& container, int val)
{
	typename T::const_iterator it =
		std::find((container.begin(), container.end(), val));

	if (it == container.end())
		throw NotFoundException();

	return it;
}
