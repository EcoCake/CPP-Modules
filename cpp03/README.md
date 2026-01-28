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