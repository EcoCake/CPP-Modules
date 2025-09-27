#include <iostream>
#include <string>
#include "Phonebook.hpp"

int main()
{
	PhoneBook	phoneBook;
	std::string	command;

	std::cout<<"Welcome to my lame phonebook!"<<std::endl;
	while (true)
	{
		std::cout<<"Enter a command (ADD, SEARCH, EXIT): ";
		std::getline(std::cin, command);
		if (std::cin.eof())
			break ;
		else if (command == "ADD") 
			phoneBook.addContact();
		else if (command == "SEARCH")
			phoneBook.searchContacts();
		else if (command == "EXIT")
			break;
	}
	std::cout<<"Goodbye!"<<std::endl;
	return 0;
}