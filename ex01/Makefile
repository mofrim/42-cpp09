# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/05/05 12:44:43 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		= RPN

VPATH = ./src ./inc

MAIN  	= main.cpp
SRC			= RPN.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CPP			= c++
HDRS		= RPN.hpp

INCDIR = ./inc

CFLAGS	= -Wall -Werror -Wextra -std=c++98 -I$(INCDIR)

# if command line var 'DBG=yes' is set activate debug options
ifeq ($(DBG),yes)
	CFLAGS	+= -g -DDEBUG=1
endif

all: $(NAME)


$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: %.cpp $(HDRS) | $(OBJDIR)
	$(CPP) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS) $(MAIN)
	$(CPP) $(CFLAGS) -o $@ $^

debug: fclean
	make DBG=yes

debug-run: debug
	./$(NAME)

clean:
	rm -rf $(OBJDIR)

val: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all -- ./$(NAME)

bear: fclean
	bear -- make

run: $(NAME)
	./$(NAME)

fclean: clean
	rm -f $(NAME)

re: fclean $(NAME)

.PHONY: all clean fclean re bear run valgrind debug debug-run
