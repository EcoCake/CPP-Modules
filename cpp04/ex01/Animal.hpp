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
	//pure virtual func, this makes the class abstract.
	virtual void makeSound() const = 0;

	std::string getType() const;
};