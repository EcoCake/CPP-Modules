#pragma once

#include <cstdlib>

#include "AForm.hpp"

class RobotomyRequestForm : public AForm
{
private:
	std::string _target;

protected:
	void executeAction() const;

public:
	RobotomyRequestForm();
	RobotomyRequestForm(const std::string& target);
	RobotomyRequestForm(const RobotomyRequestForm& other);
	RobotomyRequestForm& operator=(const RobotomyRequestForm& other);
	~RobotomyRequestForm();
};
