#pragma once

#include "Weapon.hpp"

class HumanB
{
private:
	std::string _name;
	Weapon* _weapon;  // ptr can be null hehe

public:
	HumanB(std::string name);
	~HumanB();

	void setWeapon(Weapon& weapon);
	void attack();
};

