#include "Serializer.hpp"

// all private

Serializer::Serializer()
{
}
Serializer::Serializer(const Serializer& other)
{
	(void)other;
}
Serializer& Serializer::operator=(const Serializer& other)
{
	(void)other;
	return *this;
}
Serializer::~Serializer()
{
}

// serializaton methods

// reinterpret_cast is the onlu way to cast between a ptr and an int
uintptr_t Serializer::serialize(Data* ptr)
{
	return reinterpret_cast<uintptr_t>(ptr);
}

Data* Serializer::deserialize(uintptr_t raw)
{
	// we cast the int bits back into a ptr format
	return reinterpret_cast<Data*>(raw);
}