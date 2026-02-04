#pragma once

#include "Animal.hpp"
#include "Brain.hpp"

class Cat : public Animal
{
private:
	Brain* _brain;

public:
	Cat();
	Cat(const Cat& other);
	Cat& operator=(const Cat& other);
	virtual ~Cat();

	// we must implement here otherwise cat would be also abstract
	virtual void makeSound() const;

	// helper to demonstrate deepcopy
	void setIdea(int index, std::string idea);
	std::string getIdea(int index) const;
};