#include "Zombie.hpp"

// allocate to stack, z is local var
// when we reach the end destructor is called automatically
void randomChump(std::string name)
{
	Zombie z(name);
	z.announce();
}