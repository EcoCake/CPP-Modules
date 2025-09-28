#include <iostream>
#include <string>
#include "Phonebook.hpp"
#include <cctype>
#define GREEN	"\033[32m"
#define RED		"\033[31m"
#define WHITE	"\033[37m"
#define RESET	"\033[0m"

int main()
{
	PhoneBook	phoneBook;
	std::string	command;

	std::cout<<"Welcome to my lame phonebook!"<<std::endl;
	while (true)
	{
		std::cout << "Enter a command ("
				  << GREEN << "ADD" << RESET << ", "
				  << WHITE << "SEARCH" << RESET << ", "
				  << RED << "EXIT" << RESET << "): ";
		std::getline(std::cin, command);
		for (size_t i = 0; i < command.length(); ++i)
			command[i] = std::toupper(command[i]);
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