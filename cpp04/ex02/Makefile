NAME		= idontwanttosettheworldonfire

SRC			= main.cpp Animal.cpp Dog.cpp Cat.cpp WrongAnimal.cpp WrongCat.cpp Brain.cpp
CXX			= @c++

CXXFLAGS	= -std=c++98 -Wall -Werror -Wextra 

RM			= @rm -f

OBJS		= $(SRC:.cpp=.o)

all:		$(NAME)

$(NAME):	$(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "Executable $(NAME) created."

clean:
	$(RM) $(OBJS)

fclean:		clean
	$(RM) $(NAME)

re:			fclean all

.PHONY:		all clean fclean re