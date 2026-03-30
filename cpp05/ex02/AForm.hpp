#pragma once

#include <exception>
#include <iostream>
#include <string>

#include "Bureaucrat.hpp"

class AForm
{
private:
	const std::string _name;
	bool _isSigned;
	const int _gradeToSign;
	const int _gradeToExecute;

protected:
	//derived classes implement this specific action
	virtual void executeAction() const = 0;

public:
	AForm();
	AForm(const std::string& name, int gradeToSign, int gradeToExecute);
	AForm(const AForm& other);
	AForm& operator=(const AForm& other);
	virtual ~AForm();//must be virtual

	std::string getName() const;
	bool getIsSigned() const;
	int getGradeToSign() const;
	int getGradeToExecute() const;

	void beSigned(const Bureaucrat& b);

	//the public exec wrapper that does the security checks
	void execute(Bureaucrat const& executor) const;

	class GradeTooHighException : public std::exception
	{
		virtual const char* what() const throw();
	};
	class GradeTooLowException : public std::exception
	{
		virtual const char* what() const throw();
	};
	class NotSignedException : public std::exception
	{  //NEW EXCEPTION
		virtual const char* what() const throw();
	};
};

std::ostream& operator<<(std::ostream& os, const AForm& f);
