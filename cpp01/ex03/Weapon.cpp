#include "Weapon.hpp"

Weapon::Weapon(std::string type) : _type(type)
{
}

Weapon::~Weapon()
{
}

// here we return a const reference to not copy the string
const std::string& Weapon::getType() const
{
	return this->_type;
}

void Weapon::setType(std::string newType)
{
	this->_type = newType;
}
