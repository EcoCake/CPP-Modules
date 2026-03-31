#include "Intern.hpp"

Intern::Intern()
{
	std::cout << "Intern hired." << std::endl;
}

Intern::Intern(const Intern& other)
{
	std::cout << "Intern cloned." << std::endl;
	*this = other;
}

Intern& Intern::operator=(const Intern& other)
{
	//intern has no attributes so nothing to copy
	(void)other;
	return *this;
}

Intern::~Intern()
{
	std::cout << "Intern fired." << std::endl;
}

AForm* Intern::makeShrubbery(const std::string& target) const
{
	return new ShrubberyCreationForm(target);
}

AForm* Intern::makeRobotomy(const std::string& target) const
{
	return new RobotomyRequestForm(target);
}

AForm* Intern::makePresidential(const std::string& target) const
{
	return new PresidentialPardonForm(target);
}

//make form logic

AForm* Intern::makeForm(const std::string& formName,
						const std::string& target) const
{
	//array of form names
	std::string formNames[3] = {"shrubbery creation", "robotomy request",
								"presidential pardon"};

	//array of member function pointers
	AForm* (Intern::* funcs[3])(const std::string& target)
		const = {&Intern::makeShrubbery, &Intern::makeRobotomy,
				 &Intern::makePresidential};

	//loop thru to find a match
	for (int i = 0; i < 3; i++)
	{
		if (formName == formNames[i])
		{
			std::cout << "Intern creates " << formName << std::endl;
			//call the matched function pointer
			return (this->*funcs[i])(target);
		}
	}

	//no match found
	std::cout << "Intern couldn't create form: '" << formName
			  << "' because it doesn't exist." << std::endl;
	return NULL;
}