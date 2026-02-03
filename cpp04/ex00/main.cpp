#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

int main()
{
	std::cout << "--- CORRECT ANIMAL TEST ---" << std::endl;
	const Animal* meta = new Animal();
	const Animal* j = new Dog();
	const Animal* i = new Cat();

	std::cout << j->getType() << " " << std::endl;
	std::cout << i->getType() << " " << std::endl;

	// polymorphism lesgooo
	i->makeSound();		// shall meow
	j->makeSound();		// shall woof
	meta->makeSound();	// shall be generic

	delete meta;
	delete j;  // calls dog destructor then animal
	delete i;  // same w cat

	std::cout << "---WRONG ANIMAL TEST" << std::endl;
	const WrongAnimal* wrongMeta = new WrongAnimal();
	const WrongAnimal* wrongCat = new WrongCat();

	std::cout << wrongCat->getType() << " " << std::endl;

	//no more polymorphism
	wrongCat->makeSound(); //wrong animal sound. oopsie
	wrongMeta->makeSound();

	delete wrongMeta;
	delete wrongCat; // likely only deletes wronganimal which causes leak
	//as of now we only have std::string so not big of a deal wont show leak 
	//cuz it frees enough memory block

	return 0;
}