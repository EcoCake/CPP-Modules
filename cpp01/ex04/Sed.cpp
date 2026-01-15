#include "Sed.hpp"

Sed::Sed(std::string filename) : _filename(filename)
{
}
Sed::~Sed()
{
}

void Sed::replace(std::string s1, std::string s2)
{
	// input the filestream
	std::ifstream ifs(this->_filename.c_str());

	if (!ifs.is_open())
	{
		std::cerr << "Error, unable to open file: " << this->_filename
				  << std::endl;
		return;
	}

	if (s1.empty())
	{
		std::cerr << "Error, string s1 cant be empty" << std::endl;
		ifs.close();
		return;
	}

	// we read the whole file into a string
	std::string content;
	std::string line;

	while (std::getline(ifs, line))
	{
		content += line;
		if (!ifs.eof())
			content += "\n";
	}
	ifs.close();

	// create the output file
	std::ofstream ofs((this->_filename + ".replace").c_str());
	if (!ofs.is_open())
	{
		std::cerr << "Error, cant create the output file" << std::endl;
		return;
	}

	// we gon loop till we find s1 then we erase s1 and insert s2 and move on

	size_t pos = 0;
	while (true)
	{
		pos = content.find(s1, pos);
		if (pos == std::string::npos)
			break;

		content.erase(pos, s1.length());
		content.insert(pos, s2);
		pos += s2.length();
	}

	// write result

	ofs << content;
	ofs.close();
}