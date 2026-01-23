#include "ClapTrap.hpp"

int main()
{
	std::cout << "--- CREATING CLAPTRAPS ---" << std::endl;
	ClapTrap claptrap("CLAPPY");
	ClapTrap robot("ROBO");

	std::cout << "--- ATTACK TEST ---" << std::endl;
	claptrap.attack("target_dummy");

	std::cout << "--- DAMAGE AND REPAIR TEST ---" << std::endl;
	claptrap.takeDamage(5);
	claptrap.beRepaired(3);

	std::cout << "--- DEATH TEST ---" << std::endl;
	claptrap.takeDamage(10);
	claptrap.attack("ghost"); // should fail
	claptrap.beRepaired(5); // should fail

	std::cout << "--- ENERGY DEPLETION TEST ---" << std::endl;
	// Robo has 10 energy. force to work over
	for (int i = 0; i < 11; i++)
	{
		robot.attack("spam_target");
	}

	std::cout << "\n--- DESTRUCTION ---" << std::endl;
	return 0;
}