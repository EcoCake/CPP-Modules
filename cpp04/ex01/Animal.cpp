#include "Animal.hpp"

Animal::Animal() : type("Animal")
{
	std::cout << "Animal constructed" << std::endl;
}

Animal::Animal(const Animal& other)
{
	std::cout << "Animal copy constructed" << std::endl;
	*this = other;
}

Animal& Animal::operator=(const Animal& other)
{
	if (this != &other)
		this->type = other.type;
	return *this;
}

Animal::~Animal()
{
	std::cout << "Animal destroyed" << std::endl;
}
//the animal class dont implementit
// void Animal::makeSound() const
// {
// 	std::cout << "*Genereic animal noises*" << std::endl;
// }

std::string Animal::getType() const
{
	return this->type;
}