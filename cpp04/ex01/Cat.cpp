#include "Cat.hpp"

Cat::Cat() : Animal()
{
	this->type = "Cat";
	this->_brain = new Brain(); //alloc mem
	std::cout << "Cat constructed" << std::endl;
}

Cat::Cat(const Cat& other) : Animal(other)
{
	this->type = other.type;
	//we dont do this->brain = other._brain because its a shallow. we create
	//new brain using other brains data
	this->_brain = new Brain( *other._brain );
	std::cout << "Cat copy constructed" << std::endl;
}
Cat& Cat::operator=(const Cat& other)
{
	std::cout << "Cat assigned" << std::endl;
	if (this != &other)
	{
		Animal::operator=(other); //calling parent assignment
		delete this->_brain; //delete old brain
		this->_brain = new Brain( *other._brain);//create new w copied valuesa

	}
	return *this;
}

Cat::~Cat()
{
	delete this->_brain; //mem cleanup
	std::cout << "Cat destroyed" << std::endl;
}

void Cat::setIdea(int index, std::string idea)
{
	this->_brain->ideas[index] = idea;
}

std::string Cat::getIdea(int index) const
{
	return this->_brain->ideas[index];
}


void Cat::makeSound() const
{
	std::cout << "Meow Meow" << std::endl;
}