# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/05/05 12:38:54 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		= btc

VPATH = ./src ./inc

MAIN  	= main.cpp
SRC			= BitcoinExchange.cpp CSVParser.cpp InFile.cpp Date.cpp CSVTable.cpp \
					Utils.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CPP			= c++
HDRS			= BitcoinExchange.hpp CSVParser.hpp InFile.hpp Date.hpp CSVTable.hpp \
					Utils.hpp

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
	./$(NAME) input.txt

clean:
	rm -rf $(OBJDIR)

val: $(NAME)
	valgrind --leak-check=full -- ./$(NAME) input.txt

bear: fclean
	bear -- make

run: $(NAME)
	./$(NAME) input.txt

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
