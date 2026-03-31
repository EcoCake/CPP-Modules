#include "ScalarConverter.hpp"

// private ocf, we define these but no one can use them
ScalarConverter::ScalarConverter()
{
}
ScalarConverter::ScalarConverter(const ScalarConverter& other)
{
	(void)other;
}
ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other)
{
	(void)other;
	return *this;
}
ScalarConverter::~ScalarConverter()
{
}

// helpers for printing
static void printChar(double d)
{
	std::cout << "char: ";
	// check if its impossible to convert to char (NaN, infinity or out of
	// bounds)
	if (d != d || d < std::numeric_limits<char>::min() ||
		d > std::numeric_limits<char>::max())
		std::cout << "impossible\n";
	else if (!std::isprint(static_cast<char>(d)))
		std::cout << "Non displayable\n";
	else
		std::cout << "'" << static_cast<char>(d) << "'\n";
}

static void printInt(double d)
{
	std::cout << "int: ";
	// check for NaN, infinity or out of int bounds
	if (d != d || d < std::numeric_limits<int>::min() ||
		d > std::numeric_limits<int>::max())
		std::cout << "impossible\n";
	else
		std::cout << static_cast<int>(d) << "\n";
}

static void printFloat(double d)
{
	std::cout << "float: ";
	float f = static_cast<float>(d);

	// std::cout drops the .0 automatically. we must force it to print .0f if
	// it's a whole number
	if (f == static_cast<int>(f))
		std::cout << f << ".0f\n";
	else
		std::cout << f << "f\n";
}

static void printDouble(double d)
{
	std::cout << "double: ";

	if (d == static_cast<int>(d))
		std::cout << d << ".0\n";
	else
		std::cout << d << "\n";
}

// main converting method
void ScalarConverter::convert(const std::string& literal)
{
	// find pseudo literals
	std::string pseudo[6] = {"-inff", "+inff", "nanf", "-inf", "+inf", "nan"};
	for (int i = 0; i < 6; i++)
	{
		if (literal == pseudo[i])
		{
			double val = (i < 3) ? std::strtod(pseudo[i + 3].c_str(), NULL)
								 : std::strtod(pseudo[i].c_str(), NULL);
			printChar(val);
			printInt(val);
			printFloat(val);
			printDouble(val);
			return;
		}
	}

	// find char (length 1, not a digit)
	if (literal.length() == 1 && !std::isdigit(literal[0]))
	{
		char c = literal[0];
		printChar(static_cast<double>(c));
		printInt(static_cast<double>(c));
		printFloat(static_cast<double>(c));
		printDouble(static_cast<double>(c));
		return;
	}

	// find and parse numbers (int, float, double)
	char* endptr;
	double val = std::strtod(literal.c_str(), &endptr);

	// if strtod couldnt parse anything and it isnt a single char, it's invalid
	if (*endptr != '\0' && (*endptr != 'f' || *(endptr + 1) != '\0'))
	{
		std::cout << "char: impossible\nint: impossible\nfloat: "
					 "impossible\ndouble: impossible\n";
		return;
	}

	// since we extracted the numerical value into a double,
	// we use it as the base to cast to all other types
	printChar(val);
	printInt(val);
	printFloat(val);
	printDouble(val);
}