#include "Sed.hpp"

int main(int ac, char** av)
{
	if (ac != 4)
	{
		std::cerr << "Use ./sed <filename> <s1> <s2>" << std::endl;
		return 1;
	}

	std::string filename = av[1];
	std::string s1 = av[2];
	std::string s2 = av[3];

	Sed sed(filename);
	sed.replace(s1, s2);

	return 0;
}

/*
tests:
./sed test.txt "grisha" "ginger"
./sed test.txt "g" "g"
./sed nope.txt "g" "g"
*/
