#include "Bureaucrat.hpp"
#include "Form.hpp"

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
	printHeader("Form Creation Exceptions");
	try
	{
		Form impossible("Impossible Form", 0, 50);//grade 0 is too high
	}
	catch (std::exception& e)
	{
		std::cerr << "Caught exception: " << e.what() << std::endl;
	}

	try
	{
		Form useless("Useless Form", 50, 151);//grade 151 is too low
	}
	catch (std::exception& e)
	{
		std::cerr << "Caught exception: " << e.what() << std::endl;
	}

	printHeader("Signing Forms");
	Bureaucrat dean("Dean", 1);
	Bureaucrat cass("Cass", 150);

	Form taxForm("Tax Form", 50, 50);
	std::cout << taxForm << std::endl;

	//cass tries to sign (will fail)
	cass.signForm(taxForm);
	std::cout << taxForm << std::endl;	//still not signed

	//dean tries to sign (will succeed)
	dean.signForm(taxForm);
	std::cout << taxForm << std::endl;	//now signed

	return 0;
}