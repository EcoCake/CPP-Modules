#include "Zombie.hpp"

// here we alloc n zombies in one block by valling default
// consturctor n times, then we init them and return the pointer to the
// first zombie

Zombie* zombieHorde(int N, std::string name)
{
	Zombie* horde = new Zombie[N];
	for (int i = 0; i < N; i++)
	{
		horde[i].setName(name);
	}
	return horde;
}
