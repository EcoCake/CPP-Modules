#include "Phonebook.hpp"

#include <cctype>
#include <iomanip>
#include <iostream>

PhoneBook::PhoneBook() : _currSize(0), _oldIdx(0)
{
}
PhoneBook::~PhoneBook()
{
}

bool _isValidInput(const std::string& str)
{
	for (size_t i = 0; i < str.length(); i++)
	{
		if (!isprint(str[i]))
			return false;
	}
	return true;
}

std::string getNonEmptyInput(std::string prompt)
{
	std::string input = "";
	bool isValid = false;

	while (!isValid)
	{
		std::cout << prompt;
		std::getline(std::cin, input);
		if (std::cin.eof())
			return "";
		if (input.empty())
			std::cout << "Field can't be empty. Try again." << std::endl;
		else if (!_isValidInput(input))
			std::cout << "Input contains invalid characters. Try again."
					  << std::endl;
		else
			isValid = true;
	}
	return (input);
}

bool _isNumeric(const std::string& str)
{
	if (str.empty())
		return (false);
	for (size_t i = 0; i < str.length(); i++)
	{
		if (!isdigit(str[i]))
			return (false);
	}
	return (true);
}

void PhoneBook::addContact()
{
	std::string firstName, lastName, nickname, phone, secret;

	std::cout << "--- Adding New Contact ---" << std::endl;
	firstName = getNonEmptyInput("Enter first name: ");
	if (firstName.empty())
		return;
	lastName = getNonEmptyInput("Enter last name: ");
	if (lastName.empty())
		return;
	nickname = getNonEmptyInput("Enter nickname: ");
	if (nickname.empty())
		return;
	while (true)
	{
		phone = getNonEmptyInput("Enter phone number: ");
		if (phone.empty())
			return;
		if (_isNumeric(phone))
			break;
		std::cout << "Invalid input. Phone number must contain only digits."
				  << std::endl;
	}
	secret = getNonEmptyInput("Enter darkest secret: ");
	if (secret.empty())
		return;
	this->_contacts[this->_oldIdx].setFirstName(firstName);
	this->_contacts[this->_oldIdx].setLastName(lastName);
	this->_contacts[this->_oldIdx].setNickname(nickname);
	this->_contacts[this->_oldIdx].setPhoneNumber(phone);
	this->_contacts[this->_oldIdx].setSecret(secret);
	this->_oldIdx = (this->_oldIdx + 1) % 8;
	if (this->_currSize < 8)
		this->_currSize++;
	std::cout << "Contact added!" << std::endl;
}

std::string PhoneBook::_truncate(std::string str) const
{
	if (str.length() > 10)
		return str.substr(0, 9) + ".";
	return str;
}

void PhoneBook::searchContacts() const
{
	if (this->_currSize == 0)
	{
		std::cout << "PhoneBook is empty." << std::endl;
		return;
	}
	std::cout << "|----------|----------|----------|----------|" << std::endl;
	std::cout << "|     index|first name| last name|  nickname|" << std::endl;
	std::cout << "|----------|----------|----------|----------|" << std::endl;
	for (int i = 0; i < this->_currSize; i++)
	{
		std::cout << "|" << std::setw(10) << i;
		std::cout << "|" << std::setw(10)
				  << _truncate(this->_contacts[i].getFirstName());
		std::cout << "|" << std::setw(10)
				  << _truncate(this->_contacts[i].getLastName());
		std::cout << "|" << std::setw(10)
				  << _truncate(this->_contacts[i].getNickname());
		std::cout << "|" << std::endl;
	}
	std::cout << "|----------|----------|----------|----------|" << std::endl;
	std::string input = "";
	int index = -1;
	while (true)
	{
		std::cout << "Enter an index to display: ";
		std::getline(std::cin, input);
		if (std::cin.eof())
			return;
		if (input.length() == 1 && isdigit(input[0]))
		{
			index = input[0] - '0';
			if (index >= 0 && index < this->_currSize)
			{
				_displayContact(index);
				break;
			}
		}
		std::cout << "Invalid index. Please try again." << std::endl;
	}
}

void PhoneBook::_displayContact(int index) const
{
	std::cout << "--- Contact Details ---" << std::endl;
	std::cout << "First Name:     " << this->_contacts[index].getFirstName()
			  << std::endl;
	std::cout << "Last Name:      " << this->_contacts[index].getLastName()
			  << std::endl;
	std::cout << "Nickname:       " << this->_contacts[index].getNickname()
			  << std::endl;
	std::cout << "Phone Number:   " << this->_contacts[index].getPhoneNumber()
			  << std::endl;
	std::cout << "Darkest Secret: " << this->_contacts[index].getSecret()
			  << std::endl;
}