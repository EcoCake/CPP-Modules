ex00
-------------
int this stack of cpps we learn about inheritance. we have to create a parent class.
we will have attack and repair and energy cost.

ex01
-------------
in this one we will actually create a child class ScavTrap thats based on claptrap.
in the first one we used private attributes which meant only claptrap can touch them. here we are using protected which means the inherited classes can also touch them.
when we create scavtrap cpp auto creates clap first and we need to specify which clap constructor to use in the init list (:ClapTrap(name))
when we destruct it happens in reverse. so we create clap and then scav and whne we destruct scav comes first then clap.
private: only i can touchy touch
protected: me and my children can touchy touchy
public: free access for everyone to touchy touch

ex02
-------------
this is almost the same as the prev one but we have different stats and new ability. fragtrap has the same hp as scav but has 100 energy and 30 dmg.
im getting tired of the copying here ngl

ex02
-------------
this is the diamond trap problem. diamondtrap inherits from both scav and frag and they inherit from clap. without the virtual keyword, diamond would contain 2 copies of claptrap inside it. this is messed because for exqample which hitpoint do we use?
to amke sure that there is only one instance of clap shared by everyone we modify the previous classes first, so scav will have the keyword virtual. same as frag.
originally i wanted to use the using keyword but i opted not to(lazy to argue that the cpp98 version is acceptable and has wonky syntax)
so since clap is virtual diamond trap is responsible for constructing it directly (scav and frag constructorss wont do it)
so as a summary virtual inheritance ensures that clap is constructed only once. 
diamond trap calls the clap constructor directly this is unique to the virt inheritance
we access the parents hidden variable using the scope resolution op claptrap::_name
my biggest enemy here was the construction order and not noticing that i have to overwrite the energy points.
now i get it i think :D
1.claptrap virtual base where we init stats to 10
2 scav trap sets it to 50
3.frag sets it to 100 (overwrites scav and is now gone forever)
4.diamond inherits from the current state, so wehen i wrote
this->_energypoints = scavtrap::_energypoints it was reading 100.