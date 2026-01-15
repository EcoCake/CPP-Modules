#pragma once

#include "Weapon.hpp"

// since humanA always have a weapon we pass it in the constructor
// we can use an itializer list to bind the ref instantly

class HumanA
{
private:
	std::string _name;
	Weapon& _weapon;  // cant be null must be inited

public:
	HumanA(std::string name, Weapon& weapon);
	~HumanA();

	void attack();
};
