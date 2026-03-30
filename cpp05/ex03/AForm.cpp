#include "AForm.hpp"

AForm::AForm()
	: _name("Default Form"),
	  _isSigned(false),
	  _gradeToSign(150),
	  _gradeToExecute(150)
{
	std::cout << "Form Default created." << std::endl;
}

AForm::AForm(const std::string& name, int gradeToSign, int gradeToExecute)
	: _name(name),
	  _isSigned(false),
	  _gradeToSign(gradeToSign),
	  _gradeToExecute(gradeToExecute)
{
	// validate grades immediately upon creation
	if (gradeToSign < 1 || gradeToExecute < 1)
		throw AForm::GradeTooHighException();
	if (gradeToSign > 150 || gradeToExecute > 150)
		throw AForm::GradeTooLowException();

	std::cout << "Form " << this->_name << " created." << std::endl;
}

AForm::AForm(const AForm& other)
	: _name(other._name),
	  _isSigned(other._isSigned),
	  _gradeToSign(other._gradeToSign),
	  _gradeToExecute(other._gradeToExecute)
{
	std::cout << "Form Copy created." << std::endl;
}

AForm& AForm::operator=(const AForm& other)
{
	std::cout << "Form Assignment operator called." << std::endl;
	if (this != &other)
	{
		// we can only copy _isSigned, the other 3 vars are const
		this->_isSigned = other._isSigned;
	}
	return *this;
}

AForm::~AForm()
{
	std::cout << "Form " << this->_name << " destroyed." << std::endl;
}

std::string AForm::getName() const
{
	return this->_name;
}
bool AForm::getIsSigned() const
{
	return this->_isSigned;
}
int AForm::getGradeToSign() const
{
	return this->_gradeToSign;
}
int AForm::getGradeToExecute() const
{
	return this->_gradeToExecute;
}

// functionality

void AForm::beSigned(const Bureaucrat& b)
{
	if (b.getGrade() > this->_gradeToSign)
	{
		throw AForm::GradeTooLowException();
	}
	this->_isSigned = true;
}

const char* AForm::GradeTooHighException::what() const throw()
{
	return "Form grade is too high!";
}

const char* AForm::GradeTooLowException::what() const throw()
{
	return "Form grade is too low!";
}

std::ostream& operator<<(std::ostream& os, const AForm& f)
{
	os << "Form: " << f.getName()
	   << ", Status: " << (f.getIsSigned() ? "Signed" : "Not Signed")
	   << ", Grade required to sign: " << f.getGradeToSign()
	   << ", Grade required to execute: " << f.getGradeToExecute();
	return os;
}

// execution wrapper
void AForm::execute(Bureaucrat const& executor) const
{
	if (!this->_isSigned)
		throw AForm::NotSignedException();
	if (executor.getGrade() > this->_gradeToExecute)
		throw AForm::GradeTooLowException();

	//if we survive the checks trigger the specific forms action!
	this->executeAction();
}

const char* AForm::NotSignedException::what() const throw()
{
	return "Form is not signed!";
}
