#pragma once

#include <deque>
#include <stack>

//std::stack takes two template params: the type of data and the
//underlying container (defaults is deque)
template <typename T, class Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
public:
	//ocf
	MutantStack() : std::stack<T, Container>()
	{
	}

	MutantStack(const MutantStack& other) : std::stack<T, Container>(other)
	{
	}

	MutantStack& operator=(const MutantStack& other)
	{
		if (this != &other)
		{
			std::stack<T, Container>::operator=(other);
		}
		return *this;
	}

	virtual ~MutantStack()
	{
	}

	// iterator typedef
	// we create aliases so then we can just type MutantStack<int>::iterator
	typedef typename Container::iterator iterator;
	typedef typename Container::const_iterator const_iterator;
	typedef typename Container::reverse_iterator reverse_iterator;
	typedef typename Container::const_reverse_iterator const_reverse_iterator;

	//methods
	//c is the protected underlying container of std::stack
	//we simply expose its iterators to the public
	//technically we only need iterator and const iterator but i kinda go above and beyond here.
	//we wanna make sure that std::stack behaves like a normal STL container and every standard iterable STL container (vector, list, deque) provides all four types.

	iterator begin()
	{
		return this->c.begin();
	}
	iterator end()
	{
		return this->c.end();
	}

	const_iterator begin() const
	{
		return this->c.begin();
	}
	const_iterator end() const
	{
		return this->c.end();
	}

	reverse_iterator rbegin()
	{
		return this->c.rbegin();
	}
	reverse_iterator rend()
	{
		return this->c.rend();
	}

	const_reverse_iterator rbegin() const
	{
		return this->c.rbegin();
	}
	const_reverse_iterator rend() const
	{
		return this->c.rend();
	}
};
