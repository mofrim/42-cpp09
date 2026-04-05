# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/04/04 17:47:40 by fmaurer          ###   ########.fr        #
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
	val --leak-check=full --leak-kind=all -- ./$(NAME)

bear: fclean
	bear -- make

run: $(NAME)
	./$(NAME)

fclean: clean
	rm -f $(NAME)

re: fclean $(NAME)

tests:
	@cd testing && ./update_tests.sh
	@make -C testing
	@cd testing && ./run_tests

tests-run:
	@make -C testing
	@cd testing && ./run_tests

tests-clean:
	@make -C tests fclean

.PHONY: all clean fclean re bear run valgrind tests tests-run tests-clean \
	debug debug-run
