#include "Dog.hpp"

Dog::Dog() : Animal()
{
	this->type = "Dog";
	this->_brain = new Brain(); //alloc mem
	std::cout << "Dog constructed" << std::endl;
}

Dog::Dog(const Dog& other) : Animal(other)
{
	this->type = other.type;
	//we dont do this->brain = other._brain because its a shallow. we create
	//new brain using other brains data
	this->_brain = new Brain( *other._brain );
	std::cout << "Dog copy constructed" << std::endl;
}
Dog& Dog::operator=(const Dog& other)
{
	std::cout << "Dog assigned" << std::endl;
	if (this != &other)
	{
		Animal::operator=(other); //calling parent assignment
		delete this->_brain; //delete old brain
		this->_brain = new Brain( *other._brain);//create new w copied valuesa

	}
	return *this;
}

Dog::~Dog()
{
	delete this->_brain; //mem cleanup
	std::cout << "Dog destroyed" << std::endl;
}

void Dog::setIdea(int index, std::string idea)
{
	this->_brain->ideas[index] = idea;
}

std::string Dog::getIdea(int index) const
{
	return this->_brain->ideas[index];
}

void Dog::makeSound() const
{
	std::cout << "Woof Woof" << std::endl;
}