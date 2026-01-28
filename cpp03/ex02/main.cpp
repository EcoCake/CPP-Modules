#include "FragTrap.hpp"

int main()
{
	std::cout << "CONSTRUCTION CHAINING TEST" << std::endl;
	std::cout << "(Should see ClapTrap constructor -> FragTrap constructor)"
			  << std::endl;
	{
		FragTrap frag("Boom");

		std::cout << "STATS & ATTACK TEST" << std::endl;
		// FragTrap should have 30 damage (Clap has 0 Scav has 20)
		frag.attack("Enemy");

		std::cout << "TAKING DAMAGE & REPAIR" << std::endl;
		frag.takeDamage(20); // HP 100 -> 80
		frag.beRepaired(10); // HP 80 -> 90

		std::cout << "SPECIAL ABILITY TEST" << std::endl;
		frag.highFivesGuys();

		std::cout << "DESTRUCTION CHAINING TEST" << std::endl;
		std::cout << "(Should see FragTrap destructor -> ClapTrap destructor)"
				  << std::endl;
	}  // 'frag' dies here

	std::cout << "COPY TESTS (deep copy check)" << std::endl;
	FragTrap original("OG");
	FragTrap copy(original); // copy constructor

	std::cout << "Modifying Original" << std::endl;
	original.takeDamage(50);
	original.highFivesGuys();

	std::cout << "Checking copy (should be unchanged)" << std::endl;
	// copy should still have full health if deep copy worked
	copy.attack("Clone target");
	copy.highFivesGuys();

	return 0;
}