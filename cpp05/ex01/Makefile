NAME		= Bureaucrat01

SRC			= main.cpp Bureaucrat.cpp Form.cpp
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