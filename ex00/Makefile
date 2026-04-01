# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/04/01 17:06:17 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Simple skeleton Makefile

NAME 		= btc

VPATH = ./src ./inc

MAIN  	= main.cpp
SRC			= BitcoinExchange.cpp CSVParser.cpp InFile.cpp Date.cpp CSVTable.cpp \
					utils.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CPP			= c++
HDRS			= BitcoinExchange.hpp CSVParser.hpp InFile.hpp Date.hpp CSVTable.hpp \
					utils.hpp

INCDIR = ./inc

CFLAGS	= -Wall -Werror -Wextra -std=c++98 -I$(INCDIR)

# obj/Date.o: Date.cpp
# 	$(CPP) -c $< -o $@

all: $(NAME)


$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: %.cpp $(HDRS) | $(OBJDIR)
	$(CPP) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS) $(MAIN)
	$(CPP) $(CFLAGS) -o $@ $^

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

.PHONY: all clean fclean re bear run valgrind _test tests
