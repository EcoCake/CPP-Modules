#pragma once

#include <exception>
#include <iostream>
#include <string>


class Form;//fwd declaration.

class Bureaucrat
{
private:
	const std::string _name;
	int _grade;

public:
	Bureaucrat();
	Bureaucrat(const std::string& name, int grade);
	Bureaucrat(const Bureaucrat& other);
	Bureaucrat& operator=(const Bureaucrat& other);
	~Bureaucrat();

	//getters
	std::string getName() const;
	int getGrade() const;

	//grade manipulation
	void incrementGrade();
	void decrementGrade();

	//new method
	void signForm(Form& form);

	//exceptions
	class GradeTooHighException : public std::exception
	{
	public:
		// throw() guarantees this func itself wont throw an exception, req by cpp98
		virtual const char* what() const throw();
	};

	class GradeTooLowException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};
};

std::ostream& operator<<(std::ostream& os, const Bureaucrat& b);
