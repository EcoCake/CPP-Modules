#pragma once

#include <fstream>

#include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
private:
	std::string _target;

protected:
	void executeAction() const;

public:
	ShrubberyCreationForm();
	ShrubberyCreationForm(const std::string& target);
	ShrubberyCreationForm(const ShrubberyCreationForm& other);
	ShrubberyCreationForm& operator=(const ShrubberyCreationForm& other);
	~ShrubberyCreationForm();
};
