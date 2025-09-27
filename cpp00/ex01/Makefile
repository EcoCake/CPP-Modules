CXX			= c++
CXXFLAGS	= -Wall -Werror -Wextra -std=c++98

NAME		= phonebook

SRCS		= main.cpp Phonebook.cpp Contacts.cpp
OBJS		= $(SRCS:.cpp=.o)
HEADERS		= Phonebook.hpp Contacts.hpp

all:		$(NAME)

$(NAME):	$(OBJS)
			$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

$(OBJS):	$(HEADERS)

clean:
			rm -f $(OBJS)

fclean:		clean
			rm -f $(NAME)

re:			fclean all

.PHONY:		all clean fclean re