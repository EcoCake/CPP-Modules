#include "Contacts.hpp"

Contact::Contact()
{
}
Contact::~Contact()
{
}

std::string Contact::getFirstName() const
{
	return (this->_firstName);
}
std::string Contact::getLastName() const
{
	return (this->_lastName);
}
std::string Contact::getNickname() const
{
	return (this->_nickname);
}
std::string Contact::getSecret() const
{
	return (this->_darkestSecret);
}
std::string Contact::getPhoneNumber() const
{
	return (this->_phoneNumber);
}

void Contact::setFirstName(std::string firstName)
{
	this->_firstName = firstName;
}
void Contact::setLastName(std::string lastName)
{
	this->_lastName = lastName;
}
void Contact::setNickname(std::string nickname)
{
	this->_nickname = nickname;
}
void Contact::setPhoneNumber(std::string phoneNumber)
{
	this->_phoneNumber = phoneNumber;
}
void Contact::setSecret(std::string darkestSecret)
{
	this->_darkestSecret = darkestSecret;
}
