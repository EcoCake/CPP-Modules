#pragma once

#include <iostream>
#include <string>

class Zombie
{
private:
	std::string _name;

public:
	Zombie();  // default constructor
	Zombie(std::string name);
	~Zombie();

	void announce(void);
	void setName(std::string name);	 // setter
};

Zombie* zombieHorde(int N, std::string name);