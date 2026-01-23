#include "Fixed.hpp"

// same from previous just without the print statements

Fixed::Fixed() : _fixedPointValue(0)
{
}
Fixed::Fixed(const int intVal)
{
	this->_fixedPointValue = intVal << _fractionalBits;
}
Fixed::Fixed(const float floatVal)
{
	this->_fixedPointValue = roundf(floatVal * (1 << _fractionalBits));
}
Fixed::Fixed(const Fixed& other)
{
	*this = other;
}
Fixed::~Fixed()
{
}
Fixed& Fixed::operator=(const Fixed& other)
{
	if (this != &other)
	{
		this->_fixedPointValue = other.getRawBits();
	}
	return *this;
}

float Fixed::toFloat(void) const
{
	return (float)this->_fixedPointValue / (float)(1 << _fractionalBits);
}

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

// comparison operators, i just compare the raw bits

bool Fixed::operator>(const Fixed& other) const
{
	return this->_fixedPointValue > other._fixedPointValue;
}

bool Fixed::operator<(const Fixed& other) const
{
	return this->_fixedPointValue < other._fixedPointValue;
}

bool Fixed::operator>=(const Fixed& other) const
{
	return this->_fixedPointValue >= other._fixedPointValue;
}

bool Fixed::operator<=(const Fixed& other) const
{
	return this->_fixedPointValue <= other._fixedPointValue;
}

bool Fixed::operator==(const Fixed& other) const
{
	return this->_fixedPointValue == other._fixedPointValue;
}

bool Fixed::operator!=(const Fixed& other) const
{
	return this->_fixedPointValue != other._fixedPointValue;
}

// arithmetics

Fixed Fixed::operator+(const Fixed& other) const
{
	Fixed result;
	result.setRawBits(this->_fixedPointValue + other._fixedPointValue);
	return result;
}

Fixed Fixed::operator-(const Fixed& other) const
{
	Fixed result;
	result.setRawBits(this->_fixedPointValue - other._fixedPointValue);
	return result;
}

// i cast to long to not overflow before shifting back
Fixed Fixed::operator*(const Fixed& other) const
{
	Fixed result;
	long temp = (long)this->_fixedPointValue * (long)other._fixedPointValue;
	result.setRawBits(temp >> _fractionalBits);
	return result;
}

// here i can add the protection to not crash if we divide by 0
Fixed Fixed::operator/(const Fixed& other) const
{
	Fixed result;
	if (other._fixedPointValue == 0)
	{
		std::cerr << "Error, division by 0" << std::endl;
		return result;
	}
	// shift the left to keep the precision
	long temp = (long)this->_fixedPointValue << _fractionalBits;
	result.setRawBits(temp / other._fixedPointValue);
	return result;
}

// increment decrement

Fixed& Fixed::operator++()
{
	// update then return
	this->_fixedPointValue++;
	return *this;
}

Fixed Fixed::operator++(int)
{
	// copy update and return copy
	Fixed temp(*this);
	this->_fixedPointValue++;
	return temp;
}

Fixed& Fixed::operator--()
{
	this->_fixedPointValue--;
	return *this;
}

Fixed Fixed::operator--(int)
{
	Fixed temp(*this);
	this->_fixedPointValue--;
	return temp;
}

// min max

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
	if (a < b)
		return a;
	else
		return b;
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
	if (a > b)
		return a;
	else
		return b;
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
	if (a > b)
		return a;
	else
		return b;
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
	if (a > b)
		return a;
	else
		return b;
}

// global stream op

std::ostream& operator<<(std::ostream& os, const Fixed& obj)
{
	os << obj.toFloat();
	return os;
}