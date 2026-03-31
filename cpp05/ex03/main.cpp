#include <cstdlib>
#include <ctime>

#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}

int main()
{
	printHeader("Hire the intern");
	Intern randomIntern;
	AForm* rrf;
	AForm* scf;
	AForm* ppf;
	AForm* unknown;

	printHeader("Intern creates valid forms");

	rrf = randomIntern.makeForm("robotomy request", "Dean");
	scf = randomIntern.makeForm("shrubbery creation", "Sam");
	ppf = randomIntern.makeForm("presidential pardon", "Cass");

	printHeader("Intern tries to create invalid form");

	unknown = randomIntern.makeForm("time travel request", "Bobby");

	printHeader("Cleanup");
	//we manually delete the forms because the intern used new
	delete rrf;
	delete scf;
	delete ppf;
	//unknown is NULL deleting NULL is safe in cpp
	delete unknown;

	return 0;
}