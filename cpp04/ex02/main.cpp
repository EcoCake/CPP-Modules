#include "Animal.hpp"
#include "Brain.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

#define N_ANIMALS 10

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
	//error cant instantiate abstract class
	//Animal test;
	//Animal* ptr = new Animal();

	printHeader("ARRAY OF ANIMALS TEST");

	const Animal* animals[N_ANIMALS];  // create array ptrs

	for (int i = 0; i < N_ANIMALS / 2; i++)	 // fill half dog hald cats
		animals[i] = new Dog();
	for (int i = N_ANIMALS / 2; i < N_ANIMALS; i++)
		animals[i] = new Cat();

	std::cout << "Sound check, expected: Woof then Meow" << std::endl;
	animals[0]->makeSound();
	animals[N_ANIMALS - 1]->makeSound();

	std::cout << "Deleting everything, check with valgrind" << std::endl;
	for (int i = 0; i < N_ANIMALS; i++)
		delete animals[i];

	printHeader("DEEP COPY TEST");
	Dog basic;
	basic.setIdea(0, "I want to bark");
	{
		Dog tmp = basic;  // copy constructor
		std::cout << "Original idea: " << basic.getIdea(0) << std::endl;
		std::cout << "Copy idea: " << tmp.getIdea(0) << std::endl;

		//modifying the copy
		tmp.setIdea(0, "I dont like cats");
		std::cout << "After modifying: "<<std::endl;
		std::cout << "Copy idea: " << tmp.getIdea(0) << std::endl;
		std::cout << "Original idea: " << basic.getIdea(0) << std::endl;
	}
	//if deep copy works then original will still say i wanna bark
	//tmp is destroyed after the block/
	//if shallow copy, basic would crash when accessed later or destroyed

	return 0;
}