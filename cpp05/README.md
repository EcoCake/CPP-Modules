ex00
-------------

this ex introduces exceptions. instead of returning error codes (like -1 or NULL) and using if statements we use try, throw, and catch to handle errors  without crashing.
exception (try, catch, throw):

	try block: the "danger zone". You put shi here that might fail.

	throw keyword: the "panic button". if something goes wrong (ex grade is 151), you throw an exception object. this immediately stops execution in the try block.

	catch block: the "safety net". it catches the thrown object and handles the error (ex printing the error message) so the program can continue running.

custom exception classes:
we can create your own exception types by inheriting from the standard libraries std::exception class.

	nested classes: we put GradeTooHighException inside the Bureaucrat class to keep the namespace clean. its accessed as Bureaucrat::GradeTooHighException.

	the what() method: this is a virtual function from std::exception that returns a C-string (const char*) describing the error. we override it to return our custom error messages.

	the throw() specifier: in cpp98 adding throw() to the end of a function declaration (like const char* what() const throw();) promises the compiler that this specific function will never throw an exception itself.

stack unwinding(what a fancy word for just obliteraling the obj lol)

when an exception is thrown cpp looks for the nearest catch block. as it leaves the try block to go to the catch block it automatically calls the destructors of all local objects created inside that try block. this prevents memory leaks.

issues i had:
the const name:
	since _name is const it must be inited in the constructors init list
	because it cant be changed, the assignment op (operator=) can only copy the _grade not the _name




ex01
-------------

here we add the Form class. this exercise is about managin interactions between 2 diff classes and resolving circular dependencies.

circular dependencies and forward declarations

	the problem: Bureaucrat has a function that takes a Form (signForm(Form& f)). Form has a function that takes a Bureaucrat (beSigned(Bureaucrat& b)). if Bureaucrat.hpp includes Form.hpp and Form.hpp includes Bureaucrat.hpp the compiler gets stuck in an infinite loop and crashes.(happened.tru story)

	the solution (forward declaration): in Bureaucrat.hpp instead of #include "Form.hpp", we just write class Form;. this tells the compiler: "A class named Form exists. ill give you the details later in the .cpp file." * extra note: we can only use forward declarations for pointers or references (like Form& form). if we tried to pass Form by value the compiler would need the full #include to know how much memory to allocate.

managing multiple const attributes

the Form class has three const variables: _name, _gradeToSign, and _gradeToExecute.

	init list: const variables must be assigned in the constructors init list before the constructor body runs. we cant do this->_name = name; inside the { }

	the assignment op limitation: because ocf requires a copy assignment operator (operator=), we run into a logic wall: we cant reassign const variables,therefore the operator= for Form only copies the _isSigned bool. the name and grades remain the same as when we crated the object

the "ping-pong" func interaction

we split the signing between 2 classes

	main calls bureaucrat.signForm(form)

	inside signForm it calls form.beSigned(*this)

	beSigned does the math, if the grade is too low it throws an exception. if its good it sets _isSigned = true

	the execution bounces back to signForm if an exception was thrown, catch handles it and prints the failure message. if no exception was thrown it prints the success message

ex02
-------------

the goal with this ex was to transfrom the generic Form into an abstract base class and make specific usable forms that actuallu do things when we exec.

the template method design pattern

	how i did it: the base class (AForm) has a public execute() method. this method acts as the bouncer. tt checks if the form is signed and if the Bureaucrats grade is high enough
	if the checks fail it throws an exception
	iff the checks pass, it calls this->executeAction()
	executeAction() is a protected pure virtual function (= 0) in the base class. the derived classes (Shrubbery, etc) only write the code for their specific action inside this function. they dont handle anything regarding to the security checcks

abstract base classes

by adding virtual void executeAction() const = 0; AForm becomes an abstract class just like it was in the animals cpps

	its imposs to instantiate new AForm()

	it serves strictly as a blueprint (and a security cp) for real forms


file I/O (<fstream>)

	always check if the file opened successfully (if (!outfile.is_open())), and always close it when we are done (outfile.close()).

randomness in cpp98 (<cstdlib> and <ctime>)

the RobotomyRequestForm requires a 50% chance of success

	rand(): Generates a random int. doing rand() % 2 gices either 0 or 1

	(srand): computers arent truly random. if we dont seed the rng rand() will produce the exact same seqence of nums every time we run it

	the fix: we call srand(time(NULL)); once at the very beginning of the main.cpp. this uses the current time (which is always changing) as the starting point for the math, to make sure it is indeed random


ex03
-------------

the goal is to implement a factory class (the Intern) that creates objects (AForm derivatives) based on a string input.

switchcase doesnt work on strings

	cpp switch statements only work on integral types (like int, char, or enum)

	since std::string is an object the compiler cannot evaluate it in a switch case. this is why do something else here

pointers to member functions


	the concept: just like we can have a pointer to a variable or an object, we can have a pointer to a function. in classes we can have an array of pointers to the classs own member functions

	the syntax for this looks cooked but maybe its just me lol
	AForm* (Intern::*funcs[3])(const std::string& target) const;

		AForm*: the return type of the functions

		(Intern::*funcs[3]): declares an array of 3 pointers to member functions belonging to the Intern class

		(const std::string& target): the params the functions take

		const: makes sure that the methods dont modify the Intern object

	the exec: we call the function using the this pointer: (this->*funcs[i])(target);

the simpolified factory design pattern

	the Intern is the so called factory

	we ask the factory for a product by name ("robotomy request")

	the factory handles the work of finding the right blueprint using the new and handing us back a ready to use base pointer (AForm*)