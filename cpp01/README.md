cpp01

ex00
-----------
the excercise is about understanding stack vs heap allocation.
stack alloc for example randomChump is created as a local variable, its automatic and the object dies as soon as the function scope is ending so we dont need to use delete
heap alloc like newZombie is created via new kezword and it exists until we manually destroy it with delete. its used when we need the object to exist outside of the function that created it


ex01
-----------
to create an array off objects we need the class to have a default constructor (aka no args) because when you alloc
an array in cpp it creates the objects first and u cant pass args to them individually durint tthe creation
important to use delete[] for arrays
some extra study stuff
new[N] for continuos blocks of memory for N amount of objects
new Zombie for 1 singular object
delete[] if we alloc with new[] we hafta del with it.
delete[] horde looking at the whole memory block, count how many object and call the destructor for each and every
if we would do delete horde it would only delete a single object and cause leak for the rest.


ex02
-----------
purpose of the excercise is to compare 2 ways of accessing memory.
1 is pointers and the other is references.
pointer (type*) stores memory address as per usual.
syntas as std::string* ptr = &str;
to use and get the value we have to dereference it by using *ptr

reference(type&)
its not a separat var with own address, its just an alias essentually.(diff name for the same memory location)
syntax as std::string& ref = str
use it as the og var, no dereference needed.
it must be initialized instantly and can not be NULL
also cant be reassigned.

ex03
-----------
on this ex we have to figure out where we use reference and where we use pointers based on the lifecycle of the obj
we get some hints from the subject stating that humanA always has a weapon so we can use a reference and we have to set the ref in the constructor
humanB may not always have a weapon so we can use a pointer here since pointers can be null or nullptrs and can be set later in using a function.

ex04
-----------
here we cant use .replace so we will have to write our own algo to find the words and replace them.
i use ifstream for gettting input file stream and read it into a string. im iterating from the start to end.
essentially we will erase the old word and insert the one we need and write it to result

ex05
-----------
okay so we are forced to use pointers to member funcs. definitely amazing syntax didnt want to make me jump for sure for sure.
ill just write it here
void (Harl::*ptr)(void)
which is pretty much me slapping my keyboard.
translated into human language we have a pointer to a function inside of the class Harl that returns void and takes (void) as arguement. do i love it? no. absolutely not. will i remember how to write this without googling? also no.
this nonsense esentially replacing my prescious if else logic.
so we have a declaration void (classname::*ptrname)(args)
then assignment ptrname = &classname::functionname
and then exec (this->*ptrname)(args)
we need this->*ptrname cuz the member func cant run in coid, it needs an instance of the object to run on(this case its mr Harl). "this" provides the instance here. 

ex05
-----------
we have to use the switch statements here with a fallthrough. this means we are not going to use break between them so wecan move onto the next case. in 98 it only works on ints so we will have to assignt the input string to an index, then we can switch.