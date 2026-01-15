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
