# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/04/15 20:38:04 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		= PmergeMe

VPATH = ./

SRC  	= main.cpp PmergeMe.cpp Utils.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CPP			= c++
HDRS		= PmergeMe.hpp PmergeMe-Utils.tpp PmergeMe-FJ.tpp Utils.hpp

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
	./$(NAME) 5 2 3 4 7 1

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

tester: $(NAME)
	./pm-tester.sh -q go quick

test: $(NAME)
	@nums="`shuf -i 1-100000 -n 42 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test10: $(NAME)
	@nums="`shuf -i 1-100 -n 10 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test21: $(NAME)
	@nums="`shuf -i 1-100 -n 21 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test33: $(NAME)
	@nums="`shuf -i 1-100 -n 33 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test50: $(NAME)
	@nums="`shuf -i 1-100 -n 50 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test200: $(NAME)
	@nums="`shuf -i 1-1000 -n 200 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test500: $(NAME)
	@nums="`shuf -i 1-1000 -n 500 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test1000: $(NAME)
	@nums="`shuf -i 1-100000 -n 1000 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test3000: $(NAME)
	@nums="`shuf -i 1-100000 -n 3000 | tr "\n" " "`"; echo "generated nums:"; \
		echo $$nums; ./$(NAME) $$nums

test-dbg0: debug
	./$(NAME) 7 1 5 2 3 4

test-dbg1: debug
	./$(NAME) 8 41 26 5 24 14 12 6 33 21 9

re: fclean $(NAME)

.PHONY: all clean fclean re bear run valgrind debug debug-run test-dbg0 \
	test-dbg1
