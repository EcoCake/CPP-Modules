#pragma once

#include <iostream>
#include <string>

class Animal
{
protected:
	std::string type;

public:
	Animal();
	Animal(const Animal& other);
	Animal& operator=(const Animal& other);

	// virtual destructor
	virtual ~Animal();
	//virtual method allows children to override
	virtual void makeSound() const;

	std::string getType() const;
};