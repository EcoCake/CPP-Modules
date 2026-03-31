#pragma once

#include <iostream>
#include <string>

#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

class Intern
{
private:
	//helper methods to create specific forms
	AForm* makeShrubbery(const std::string& target) const;
	AForm* makeRobotomy(const std::string& target) const;
	AForm* makePresidential(const std::string& target) const;

public:
	Intern();
	Intern(const Intern& other);
	Intern& operator=(const Intern& other);
	~Intern();

	AForm* makeForm(const std::string& formName,
					const std::string& target) const;
};
