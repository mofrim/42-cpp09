# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/04/09 15:01:24 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		= PmergeMe

VPATH = ./

SRC  	= main.cpp PmergeMe.cpp Utils.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CPP			= c++
HDRS		= PmergeMe.hpp Utils.hpp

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
	val --leak-check=full --leak-kind=all -- ./$(NAME)

bear: fclean
	bear -- make

run: $(NAME)
	./$(NAME)

fclean: clean
	rm -f $(NAME)

#### Tests ####

test: $(NAME)
	@nums="`shuf -i 1-100000 -n 42 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test3000: $(NAME)
	@nums="`shuf -i 1-100000 -n 3000 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

re: fclean $(NAME)

.PHONY: all clean fclean re bear run valgrind debug debug-run
