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
	// we define the array of pointers to member funcs
	void (Harl::* ptr_complain[4])(void) = {&Harl::debug, &Harl::info,
											&Harl::warning, &Harl::error};

	// here we define an array of strings to those functions
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};

	// now the ez part to loop to find the matching
	for (int i = 0; i < 4; i++)
	{
		if (levels[i] == level)
		{
			// this in ze readme, call the func using ptr
			// obj->*ptr
			(this->*ptr_complain[i])();
			return;
		}
	}

	std::cout << "[Probably complaining that there is not a level for this one]"
			  << std::endl;
}
