#include "Zombie.hpp"

#define N_ZOMBIES 5

int main()
{
	std::cout << "---Calling zombieHorde---" << std::endl;
	Zombie* horde = zombieHorde(N_ZOMBIES, "HordeZambabies");

	std::cout << "---Announcing ze horde---" << std::endl;
	for (int i = 0; i < N_ZOMBIES; i++)
	{
		horde[i].announce();
	}

	std::cout << "---Delete the horde---" << std::endl;
	delete[] horde;

	return 0;
}
