#include "Harl.hpp"

Harl::Harl()
{
}

Harl::~Harl()
{
}

void Harl::debug(void)
{
	std::cout << "[ DEBUG ]" << std::endl;
	std::cout << "I love having extra bacon for my "
				 "7XL-double-cheese-triple-pickle-special-ketchup burger. I "
				 "really do!"
			  << std::endl;
}

void Harl::info(void)
{
	std::cout << "[ INFO ]" << std::endl;
	std::cout << "I cannot believe adding extra bacon costs more money. You "
				 "didn't put enough bacon in my burger! If you did, I wouldn't "
				 "be asking for more!"
			  << std::endl;
}

void Harl::warning(void)
{
	std::cout << "[ WARNING ]" << std::endl;
	std::cout
		<< "I think I deserve to have some extra bacon for free. I've been "
		   "coming for years whereas you started working here since last month."
		<< std::endl;
}

void Harl::error(void)
{
	std::cout << "[ ERROR ]" << std::endl;
	std::cout << "This is unacceptable! I want to speak to the manager now."
			  << std::endl;
}

void Harl::complain(std::string level)
{
	// array for the levels
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};

	// find index
	int i = 0;
	while (i < 4 && levels[i] != level)
		i++;

	//  switch ont the int idx and we let the cases fall through
	switch (i)
	{
	case 0:
		this->debug();
		std::cout << std::endl;
		// fall through
	case 1:
		this->info();
		std::cout << std::endl;
		// fall through
	case 2:
		this->warning();
		std::cout << std::endl;
		// fall through
	case 3:
		this->error();
		std::cout << std::endl;
		break;	// we shall stop here
	default:
		std::cout << "[ Probably complaining about insignificant problems ]"
				  << std::endl;
	}
}