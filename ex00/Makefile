# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/04/03 21:34:15 by fmaurer          ###   ########.fr        #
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
	val --leak-check=full --leak-kind=all -- ./$(NAME)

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

# TEST_DIR = tests
# TEST_SRCS_BASE = btc_tests.cpp test_utils.cpp
# TEST_SRCS_FILES = CSVParser_tests.cpp Date_tests.cpp CSVTable_tests.cpp
# TEST_SRCS = $(patsubst %.cpp,$(TEST_DIR)/%.cpp,$(TEST_SRCS_BASE))
# TEST_SRCS += $(patsubst %.cpp,$(TEST_DIR)/%.cpp,$(TEST_SRCS_FILES))
# TESTHDR = $(TEST_DIR)/all_tests.hpp
# tests: $(TEST_SRCS) $(SRC)
# 	$(CPP) $(CFLAGS) -I. -o btc_tests $^
# 	./btc_tests

.PHONY: all clean fclean re bear run valgrind tests tests-run tests-clean \
	debug debug-run
