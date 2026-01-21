#include "Fixed.hpp"

Fixed::Fixed() : _fixedPointValue(0)
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed& other)
{
	std::cout << "Copy constuctore called" << std::endl;
	// here we could use the assignment op to not duplicate code
	//  but i choose to just simplu copy the value and call it a day
	this->_fixedPointValue = other.getRawBits();
}
Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assingment operator called" << std::endl;
	if (this != &other)
	{
		this->_fixedPointValue = other.getRawBits();
	}
	// return current object so we can chain them lik a=b=c
	return *this;
}

Fixed::~Fixed()
{
	std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member func called" << std::endl;
	return this->_fixedPointValue;
}

void Fixed::setRawBits(int const raw)
{
	this->_fixedPointValue = raw;
}