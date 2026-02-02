#pragma once

#include "ClapTrap.hpp"

//scavtrap gets all data/methods from clap

class ScavTrap : virtual public ClapTrap
{
	public:
	ScavTrap();
	ScavTrap(std::string name);
	ScavTrap(const ScavTrap& other);
	ScavTrap& operator=(const ScavTrap& other);
	~ScavTrap();

	//for overriding the attack function
	void attack(const std::string& target);

	//special ability
	void guardGate();
};