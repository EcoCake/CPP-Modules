#include "Zombie.hpp"

// constructor
Zombie::Zombie(std::string name) : _name(name)
{
}

// destructor
Zombie::~Zombie()
{
	std::cout << this->_name << ": destroyed" << std::endl;
}

void Zombie::announce(void)
{
	std::cout << this->_name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}