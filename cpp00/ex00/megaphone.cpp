#include <cctype>
#include <iostream>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

int main(int ac, char** av)
{
	if (ac == 1)
		std::cout << RED << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << RESET;
	else
	{
		std::cout << GREEN;
		for (int i = 1; i < ac; i++)
		{
			for (int j = 0; av[i][j]; j++)
				std::cout << (char)std::toupper(av[i][j]);
		}
		std::cout << RESET;
	}
	std::cout << std::endl;
	return 0;
}