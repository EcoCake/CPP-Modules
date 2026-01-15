#include "HumanB.hpp"

// we init the ptr to NULL (if it wasn cpp98 we could use nullptr)
HumanB::HumanB(std::string name) : _name(name), _weapon(NULL)
{
}

HumanB::~HumanB()
{
}

void HumanB::setWeapon(Weapon& weapon)
{
	this->_weapon = &weapon;
}

void HumanB::attack()
{
	if (this->_weapon != NULL)
	{
		std::cout << this->_name << " attacks with their "
				  << this->_weapon->getType() << std::endl;
	}
	else
	{
		std::cout << this->_name << " has no weapon" << std::endl;
	}
}