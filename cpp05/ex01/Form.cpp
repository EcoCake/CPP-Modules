#include "Form.hpp"

Form::Form()
	: _name("Default Form"),
	  _isSigned(false),
	  _gradeToSign(150),
	  _gradeToExecute(150)
{
	std::cout << "Form Default created." << std::endl;
}

Form::Form(const std::string& name, int gradeToSign, int gradeToExecute)
	: _name(name),
	  _isSigned(false),
	  _gradeToSign(gradeToSign),
	  _gradeToExecute(gradeToExecute)
{
	//validate grades immediately upon creation
	if (gradeToSign < 1 || gradeToExecute < 1)
		throw Form::GradeTooHighException();
	if (gradeToSign > 150 || gradeToExecute > 150)
		throw Form::GradeTooLowException();

	std::cout << "Form " << this->_name << " created." << std::endl;
}

Form::Form(const Form& other)
	: _name(other._name),
	  _isSigned(other._isSigned),
	  _gradeToSign(other._gradeToSign),
	  _gradeToExecute(other._gradeToExecute)
{
	std::cout << "Form Copy created." << std::endl;
}

Form& Form::operator=(const Form& other)
{
	std::cout << "Form Assignment operator called." << std::endl;
	if (this != &other)
	{
		//we can only copy _isSigned, the other 3 vars are const
		this->_isSigned = other._isSigned;
	}
	return *this;
}

Form::~Form()
{
	std::cout << "Form " << this->_name << " destroyed." << std::endl;
}


std::string Form::getName() const
{
	return this->_name;
}
bool Form::getIsSigned() const
{
	return this->_isSigned;
}
int Form::getGradeToSign() const
{
	return this->_gradeToSign;
}
int Form::getGradeToExecute() const
{
	return this->_gradeToExecute;
}

//functionality

void Form::beSigned(const Bureaucrat& b)
{
	if (b.getGrade() > this->_gradeToSign)
	{
		throw Form::GradeTooLowException();
	}
	this->_isSigned = true;
}

const char* Form::GradeTooHighException::what() const throw()
{
	return "Form grade is too high!";
}

const char* Form::GradeTooLowException::what() const throw()
{
	return "Form grade is too low!";
}


std::ostream& operator<<(std::ostream& os, const Form& f)
{
	os << "Form: " << f.getName()
	   << ", Status: " << (f.getIsSigned() ? "Signed" : "Not Signed")
	   << ", Grade required to sign: " << f.getGradeToSign()
	   << ", Grade required to execute: " << f.getGradeToExecute();
	return os;
}