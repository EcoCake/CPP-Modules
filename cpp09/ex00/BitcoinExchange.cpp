#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _db(other._db)
{
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
	if (this != &other)
	{
		this->_db = other._db;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

std::string BitcoinExchange::trim(const std::string& str) const
{
	size_t first = str.find_first_not_of(" \t\n\r");
	if (first == std::string::npos)
		return "";
	size_t last = str.find_last_not_of(" \t\n\r");
	return str.substr(first, (last - first + 1));
}

bool BitcoinExchange::isValidDate(const std::string& date) const
{
	if (date.length() != 10)
		return false;
	if (date[4] != '-' || date[7] != '-')
		return false;

	for (int i = 0; i < 10; i++)
	{
		if (i == 4 || i == 7)
			continue;
		if (!isdigit(date[i]))
			return false;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (year < 2009 || month < 1 || month > 12 || day < 1 || day > 31)
		return false; // btc started in 2009

	//month specific limits
	if (day == 31 &&
		(month == 2 || month == 4 || month == 6 || month == 9 || month == 11))
		return false;

	//leap year logic for february
	if (month == 2)
	{
		bool isLeap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
		if (day > 29 || (!isLeap && day > 28))
			return false;
	}
	return true;
}

bool BitcoinExchange::isValidValue(const std::string& valStr, double& val) const
{
	char* endptr;
	val = std::strtod(valStr.c_str(), &endptr);

	// nothing was read at all ("" or "f")
	if (endptr == valStr.c_str())
		return false;

	// skip a float f at the very end ("1.5f")
	if (*endptr == 'f')
		endptr++;

	// check if conversion failed (leftover chars like "1.2.3" or "1fabc")
	if (*endptr != '\0')
		return false;

	return true;
}

void BitcoinExchange::loadDatabase(const std::string& filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		throw std::runtime_error("Error: could not open database file");
	}

	std::string line;
	std::getline(file, line); //skip the header

	while (std::getline(file, line))
	{
		size_t commaPos = line.find(',');
		if (commaPos != std::string::npos)
		{
			std::string date = trim(line.substr(0, commaPos));
			std::string rateStr = trim(line.substr(commaPos + 1));

			double rate = std::strtod(rateStr.c_str(), NULL);
			_db[date] = rate; // add into map
		}
	}
	file.close();
}

void BitcoinExchange::processInput(const std::string& filename) const
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: could not open file" << std::endl;
		return;
	}

	std::string line;
	std::getline(file, line);

	if (line != "date | value")
	{
		//if its not the header we need to process it, rewind
		file.seekg(0);
	}

	while (std::getline(file, line))
	{
		if (line.empty())
			continue;

		size_t delimPos = line.find(" | ");
		if (delimPos == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string date = line.substr(0, delimPos);
		std::string valStr = line.substr(delimPos + 3);
		double val = 0.0;

		//format is strictly "date | value", any extra whitespace is bad input
		if (date.find_first_of(" \t\r") != std::string::npos
			|| valStr.find_first_of(" \t\r") != std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		if (!isValidDate(date))
		{
			std::cerr << "Error: bad input => " << date << std::endl;
			continue;
		}

		if (!isValidValue(valStr, val) || val < 0)
		{
			std::cerr << "Error: not a positive number" << std::endl;
			continue;
		}

		if (val > 1000.0)
		{
			std::cerr << "Error: too large a number" << std::endl;
			continue;
		}

		//upper_bound returns an iterator to the first element that is bigger
		//than date
		std::map<std::string, double>::const_iterator it =
			_db.upper_bound(date);

		if (it == _db.begin())
		{
			std::cerr << "Error: no data found prior to " << date << std::endl;
			continue;
		}

		//since we want the closest lower date we move back one element
		--it;

		double result = val * it->second;
		std::cout << date << " => " << valStr << " = " << result << std::endl;
	}
	file.close();
}