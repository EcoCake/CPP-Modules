#include "Fixed.hpp"

Fixed::Fixed() : _fixedPointValue(0)
{
	std::cout << "Default constructor called" << std::endl;
}

// int constructor shifts left by 8
Fixed::Fixed(const int intVal)
{
	std::cout << "Int constructor called" << std::endl;
	// 1 becomes 256 (1 << 8)
	this->_fixedPointValue = intVal << _fractionalBits;
}

// float constructor multiply by 256 and round
Fixed::Fixed(const float floatVal)
{
	std::cout << "Float constructor called" << std::endl;
	// 42.42 becomes roundf(42.42 * 256) -> 10859.52 -> 10860
	this->_fixedPointValue = roundf(floatVal * (1 << _fractionalBits));
}

Fixed::Fixed(const Fixed& other)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
	{
		this->_fixedPointValue = other.getRawBits();
	}
	return *this;
}

Fixed::~Fixed()
{
	std::cout << "Destructor called" << std::endl;
}

// to float divide raw value by 256
float Fixed::toFloat(void) const
{
	// must cast to float otherwise it does integer division
	return (float)this->_fixedPointValue / (float)(1 << _fractionalBits);
}

// to int shift to the right
int Fixed::toInt(void) const
{
	return this->_fixedPointValue >> _fractionalBits;
}

int Fixed::getRawBits(void) const
{
	return this->_fixedPointValue;
}

void Fixed::setRawBits(int const raw)
{
	this->_fixedPointValue = raw;
}

// this allows std::cout << a
// we print the readable float version using toFloat()
std::ostream& operator<<(std::ostream& os, const Fixed& obj)
{
	os << obj.toFloat();
	return os;
}