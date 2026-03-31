#pragma once

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

class ScalarConverter
{
private:
	//putting these in private makes the class non instantiable
	ScalarConverter();
	ScalarConverter(const ScalarConverter& other);
	ScalarConverter& operator=(const ScalarConverter& other);
	~ScalarConverter();

public:
	//the only public member is the static method
	static void convert(const std::string& literal);
};
