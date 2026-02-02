#include "DiamondTrap.hpp"

// i spent a lot of time on this pls appreciate it

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}

int main()
{
	printHeader(" CONSTRUCTION CHAINING & IDENTITY");
	std::cout << "Expected: ClapTrap -> ScavTrap -> FragTrap -> DiamondTrap"
			  << std::endl;
	{
		DiamondTrap monster("Doge");

		printHeader("IDENTITY CHECK (whoAmI)");
		// should print: "I am DiamondTrap Doge, and my ClapTrap name is
		// Doge_clap_name"
		monster.whoAmI();

		printHeader("STATS & ABILITY MIX TEST");
		// attack check
		// logic: should say "ScavTrap... attacks" (inherits from ScavTrap)
		// damage: should say "causing 30 points of damage" (inherots from
		// FragTrap stats)
		std::cout << "Testing Attack (hybrid nature):" << std::endl;
		monster.attack("Coin");

		std::cout << "\nTesting Special Abilities:" << std::endl;
		monster.highFivesGuys();  // from FragTrap
		monster.guardGate();	  // from ScavTrap

		printHeader("ENERGY DEPLETION TEST");
		// DiamondTrap inherits 50 Energy from ScavTrap.
		// we use them all to ensure we inherited the correct energy stat.
		std::cout << "Using up energy..." << std::endl;
		for (int i = 0; i < 50; i++)
		{
			monster.attack("Dummy");
		}
		std::cout << "Trying one more attack (should fail):" << std::endl;
		monster.attack("Elon"); // should say "No energy"
	}  // end of scope -> destructors called

	printHeader("DEEP COPY & ASSIGNMENT");
	std::cout << "Test: Creating 'Original' and 'Copy'..." << std::endl;
	DiamondTrap original("Original");
	DiamondTrap copy(original);

	std::cout << "Test: Modifying original..." << std::endl;
	original.whoAmI();

	// changing assignment to ensure deep copy
	DiamondTrap assigned("Temp");
	assigned = original;

	std::cout << "Test: Calling whoAmI on Assigned Object (should match "
				 "Original)..."
			  << std::endl;
	assigned.whoAmI();

	printHeader("FINAL DESTRUCTION");
	return 0;
}