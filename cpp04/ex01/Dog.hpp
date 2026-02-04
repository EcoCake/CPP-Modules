#pragma once

#include "Animal.hpp"
#include "Brain.hpp"

class Dog : public Animal
{
private:
	Brain* _brain;

public:
	Dog();
	Dog(const Dog& other);
	Dog& operator=(const Dog& other);
	virtual ~Dog();

	// we must implement here otherwise dog would be also abstract
	virtual void makeSound() const;

	//helper to demonstrate deepcopy
	void setIdea(int index, std::string idea);
	std::string getIdea(int index) const;
};