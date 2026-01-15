#include "Harl.hpp"

int main()
{
	Harl harl;

	// debug test
	harl.complain("DEBUG");
	std::cout << std::endl;

	// info test
	harl.complain("INFO");
	std::cout << std::endl;

	// warning test
	harl.complain("WARNING");
	std::cout << std::endl;

	// eroor test
	harl.complain("ERROR");
	std::cout << std::endl;

	// incalid stuff test
	harl.complain("BEEPBOOP");
	std::cout << std::endl;

	// also invalid cuz its case sensitive
	harl.complain("debug");
	std::cout << std::endl;

	// empty will not print
	harl.complain("");
	std::cout << std::endl;

	return 0;
}