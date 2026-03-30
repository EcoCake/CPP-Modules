#include "AForm.hpp"
#include "Bureaucrat.hpp"

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}
#include <cstdlib>
#include <ctime>

#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

int main()
{
	//random number generator for the Robotomy Form
	srand(time(NULL));

	printHeader("Creating Bureaucrats");
	Bureaucrat dean("Dean", 1);
	Bureaucrat sam("Sam", 50);
	Bureaucrat cass("Cass", 150);

	printHeader("Creating Forms");
	ShrubberyCreationForm shrub("Garden");
	RobotomyRequestForm robot("Bro");
	PresidentialPardonForm pardon("Kliff");

	printHeader("Execution Failures (Unsigned / Low Grade)");
	//unsigned failure
	dean.executeForm(shrub);

	dean.signForm(shrub);

	//low grade execution failure
	cass.executeForm(shrub);

	printHeader("Successful Executions");
	//dean executes the shrubbery check dir for 'Garden_shrubbery'

	dean.executeForm(shrub);

	printHeader("Robotomy");
	dean.signForm(robot);
	sam.executeForm(robot);//Exec needs 45. this should fail
	dean.executeForm(robot);//dean has grade 1 this should succeed

	printHeader("Presidential Pardon");
	dean.signForm(pardon);
	dean.executeForm(pardon);

	printHeader("Cleanup");

	return 0;
}