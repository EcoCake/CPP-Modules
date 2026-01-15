#include "Zombie.hpp"

// new allocs to heap it doesnt get destroyed when func ends
Zombie* newZombie(std::string name)
{
	return new Zombie(name);
}