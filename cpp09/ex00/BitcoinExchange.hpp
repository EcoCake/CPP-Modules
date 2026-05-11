#pragma once

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

class BitcoinExchange
{
private:
	std::map<std::string, double> _db;

	// helper functions for parsing and validation
	bool isValidDate(const std::string& date) const;
	bool isValidValue(const std::string& valStr, double& val) const;
	std::string trim(const std::string& str) const;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange& other);
	BitcoinExchange& operator=(const BitcoinExchange& other);
	~BitcoinExchange();

	void loadDatabase(const std::string& filename);
	void processInput(const std::string& filename) const;
};
