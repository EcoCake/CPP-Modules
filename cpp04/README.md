ex00
-------------
here we are using the virtual keyword again. with this we can look at what object is in memory instead of just looking at the pointer type (animal)
we always have to make our destructor virtual in a polymorphic base class. if we dont, when we delete Dog through an animal* the pointer will cause leaks. the dog will not be cleaned up
without virtual cpp decides with func to call in compile time(static binding). with virtual cpp decides at runtime (dynamic binding) by looking at the obj table
wrong cat prints the wrong sound becuase wronganimal::makesound is not virtual so the compiler just sees wronganimal* ptr and hardcodes the call to wronganimal makesound and completely ignores that its pointing to the cat 
in the wrong classes we present what happens without the virtual kw
the destructor and the makesound is not virtual. even if we define make sound in wrong cat cpp wont find it if we call from wronganimal* ptr because there is no link established in the parent.