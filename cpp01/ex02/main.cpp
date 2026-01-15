#include <iostream>
#include <string>

#define RESET "\033[0m"
#define CYAN "\033[36m"
#define GREEN "\033[32m"

int main()
{
	// init the string
	std::string str = "HI THIS IS BRAIN";

	// create ptr takes addr of str
	std::string* stringPtr = &str;

	// create reference(hafta be initialized when declared)
	// strRef is just a new name for str
	std::string& stringRef = str;

	std::cout << CYAN << "---Memory addresses---" << RESET << std::endl;

	// address of og string
	std::cout << "Address of string variable: " << &str << std::endl;

	// adress held my ptr(to str)
	std::cout << "Address held by strPtr: " << stringPtr << std::endl;

	// adress of ref(points to str) &strRed gives adress of obj it refers to
	std::cout << "Address held by strRef: " << &stringRef << std::endl;

	std::cout << GREEN << "---Values---" << RESET << std::endl;

	// og value
	std::cout << "Value of string variable: " << str << std::endl;

	// dereferenc the ptr to get value
	std::cout << "Value pointed to by ptr: " << *stringPtr << std::endl;

	// access the reference(no deref needed)
	std::cout << "Value pointed to by ref: " << stringRef << std::endl;

	return 0;
}