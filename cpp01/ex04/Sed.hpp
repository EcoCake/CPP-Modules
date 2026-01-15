#pragma once

#include <string>
#include <iostream>
#include <fstream>

class Sed
{
	private:
	std::string _filename;

	public:
	Sed(std::string filename);
	~Sed();

	void replace(std::string s1, std::string s2);
};