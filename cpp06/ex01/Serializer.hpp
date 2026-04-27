#pragma once

#include <stdint.h>	 //or uintptr_t

#include "Data.hpp"

class Serializer
{
private:
	// private constructors prevent instantiation
	Serializer();
	Serializer(const Serializer& other);
	Serializer& operator=(const Serializer& other);
	~Serializer();

public:
	static uintptr_t serialize(Data* ptr);
	static Data* deserialize(uintptr_t raw);
};
