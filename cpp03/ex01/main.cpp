#include "ScavTrap.hpp"

int main()
{
	std::cout << "CONSTRUCTION CHAINING TEST" << std::endl;
	std::cout << "(Should see ClapTrap constructor -> ScavTrap constructor)"
			  << std::endl;
	{
		// we use a block scope {} so we can see destruction happen immediately
		ScavTrap robot("Jeff");

		std::cout << "STATS & ATTACK TEST" << std::endl;
		// ScavTrap should have 20 damage, not 0
		robot.attack("Magik");

		std::cout
			<< "TAKING DAMAGE & REPAIR (inherited from ClapTrap)"
			<< std::endl;
		robot.takeDamage(10);
		robot.beRepaired(10);

		std::cout << "SPECIAL ABILITY TEST" << std::endl;
		robot.guardGate();

		std::cout << "DESTRUCTION CHAINING TEST" << std::endl;
		std::cout << "(Should see ScavTrap destructor -> ClapTrap destructor)"
				  << std::endl;
	}
	// 'Jeff' goes out of scope here triggering destructors

	std::cout << "--------------------------------------------------"
			  << std::endl;

	std::cout << "COPY TESTS (deep copy check)" << std::endl;
	ScavTrap original("OG");
	ScavTrap copy(original); // copy constructor

	original.takeDamage(50);
	std::cout << "OG HP changed. checking copy:" << std::endl;
	copy.attack(
		"clone target");  // should still work fine independent of original

	return 0;
}