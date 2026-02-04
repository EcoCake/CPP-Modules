#include "WrongCat.hpp"
#include <stdlib.h>

WrongCat::WrongCat()
{
	this->type = "WrongCat";
	std::cout << "WrongCat constructed" << std::endl;
}

WrongCat::WrongCat(const WrongCat& other) : WrongAnimal(other)
{
	std::cout << "WrongCat copy constructed" << std::endl;
	*this = other;
}

WrongCat& WrongCat::operator=(const WrongCat& other)
{
	std::cout << "WrongCat assigned" << std::endl;
	if (this != &other)
		WrongAnimal::operator=(other);
	return *this;
}

WrongCat::~WrongCat()
{
	std::cout << "WrongCat destroyed" << std::endl;
}

// if we call this func via (WrongAnimal* cat = new WrongCat()),
// cpp will ignore this and call WrongAnimal::makeSound() instead
void WrongCat::makeSound() const
{
	std::cout << "Meow? (I shouldn't be heard if cast to base)" << std::endl;
}