#pragma once
#include "Contacts.hpp"

class PhoneBook
{
	private:
			Contact 	_contacts[8];
			int			_currSize;
			int			_oldIdx;
			std::string	_truncate(std::string str) const;
			void		_displayContact(int idx) const;

	public:
			PhoneBook();
			~PhoneBook();

			void		addContact();
			void		searchContact() const;
			void		searchContacts() const;

};