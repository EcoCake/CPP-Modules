#include <iostream>

#include "Serializer.hpp"

void printHeader(std::string title)
{
	std::cout << "\n=================================================="
			  << std::endl;
	std::cout << title << std::endl;
	std::cout << "=================================================="
			  << std::endl;
}

int main()
{
	printHeader("INIT DATA");
	Data myData;
	myData.id = 42;
	myData.name = "Tomodachi Life";
	myData.value = 3.14f;

	std::cout << "Original Data Address: " << &myData << std::endl;
	std::cout << "Data Contents -> ID: " << myData.id
			  << ", name: " << myData.name << ", value: " << myData.value
			  << std::endl;

	printHeader("SERIALIZATION");

	// turn the ptr into an int
	uintptr_t rawVal = Serializer::serialize(&myData);

	// print in hex to see that it matches the memory address
	std::cout << "Serialized uintptr_t value (decimal): " << rawVal
			  << std::endl;
	std::cout << "Serialized uintptr_t value (hex):     0x" << std::hex
			  << rawVal << std::dec << std::endl;

	std::cout << "\n=== 3. Deserialization ===" << std::endl;
	// turn the int back into a ptr
	Data* deserializedData = Serializer::deserialize(rawVal);

	std::cout << "Deserialized Data Address: " << deserializedData << std::endl;

	printHeader("VERIFICATION");
	if (deserializedData == &myData)
	{
		std::cout << "On success the pointers shall mathc perfectly"
				  << std::endl;
		std::cout << "Recovered Data -> ID: " << deserializedData->id
				  << ", name: " << deserializedData->name
				  << ", value: " << deserializedData->value << std::endl;
	}
	else
	{
		std::cout << "Pointers do not match" << std::endl;
	}

	return 0;
}