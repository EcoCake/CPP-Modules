#include "DiamondTrap.hpp"

DiamondTrap::DiamondTrap()
	: ClapTrap("default_clap_name"), ScavTrap(), FragTrap(), _name("default")
{
	// manually setting stats according to subject
	this->_hitPoints = FragTrap::_hitPoints;		// 100
	this->_energyPoints = ScavTrap::_energyPoints;	// 50
	this->_attackDamage = FragTrap::_attackDamage;	// 30

	std::cout << "DiamondTrap Default Constructor called" << std::endl;
}

// parameterized constructor
DiamondTrap::DiamondTrap(std::string name)
	: ClapTrap(name + "_clap_name"),  // construct the single ClapTrap base
	  ScavTrap(name),
	  FragTrap(name),
	  _name(name)  // init our own private name
{
	// set stats
	this->_hitPoints = FragTrap::_hitPoints;
	this->_energyPoints = 50; //this have to be manual bevause of the order of the inheritance. idiot overwrites it
	this->_attackDamage = FragTrap::_attackDamage;

	std::cout << "DiamondTrap " << this->_name << " constructed!" << std::endl;
}

DiamondTrap::DiamondTrap(const DiamondTrap& other)
	: ClapTrap(other), ScavTrap(other), FragTrap(other)
{
	std::cout << "DiamondTrap Copy Constructor called" << std::endl;
	*this = other;
}

DiamondTrap& DiamondTrap::operator=(const DiamondTrap& other)
{
	std::cout << "DiamondTrap Copy Assignment Operator called" << std::endl;
	if (this != &other)
	{
		ClapTrap::operator=(other);
		this->_name = other._name;
	}
	return *this;
}

DiamondTrap::~DiamondTrap()
{
	std::cout << "DiamondTrap " << this->_name << " destroyed!" << std::endl;
}
// overriden attack to use scavs
void DiamondTrap::attack(const std::string& target)
{
	ScavTrap::attack(target);
}

// special function
void DiamondTrap::whoAmI()
{
	std::cout << "I am DiamondTrap " << this->_name
			  << ", and my ClapTrap name is " << ClapTrap::_name << std::endl;
}