#include "Zombie.hpp"

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"

void print_header(std::string title)
{
	std::cout << CYAN << "\n----------------------------------------"
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "----------------------------------------" << RESET
			  << std::endl;
}

int main()
{
	print_header("Heap allocation (newZombie)");

	std::cout << "Creating HeapZombie using newZombie()" << std::endl;
	Zombie* heapZombie = newZombie("HeapZombie");

	std::cout << "Target announces itself:" << std::endl;
	heapZombie->announce();

	std::cout << "Exiting the scope he is still alive" << std::endl;

	print_header(" Stack Allocation (randomChump)");

	std::cout << "Calling randomChump(StackZombie)" << std::endl;
	randomChump("StackZombie");

	std::cout << "Back in main StackZombie is dead" << std::endl;

	print_header("Double check if HeapZombie is still alive");

	std::cout << GREEN << "Calling announce() on HeapZombie again" << RESET
			  << std::endl;
	heapZombie->announce();
	std::cout << "Yup, he still there. Time to change that" << std::endl;

	print_header("Manual Cleanup");

	std::cout << "Manually deleting HeapZombie" << std::endl;
	delete heapZombie;

	std::cout << RED << "HeapZombie is now destroyed" << RESET << std::endl;

	return 0;
}
