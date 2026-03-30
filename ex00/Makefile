# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/01 11:45:58 by fmaurer           #+#    #+#              #
#    Updated: 2026/03/30 17:20:40 by fmaurer          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Simple skeleton Makefile

NAME 		= btc

VPATH 	= .
MAIN  	= main.cpp
SRC			= BitcoinExchange.cpp CSVParser.cpp InFile.cpp Date.cpp CSVTable.cpp \
					utils.cpp
OBJDIR	= obj
OBJS		= $(patsubst %.cpp,$(OBJDIR)/%.o,$(SRC))
CFLAGS	= -Wall -Werror -Wextra -std=c++98
CPP			= c++
HDR			= BitcoinExchange.hpp CSVParser.hpp InFile.hpp Date.hpp CSVTable.hpp \
					utils.hpp

all: $(NAME)

$(OBJDIR):
	mkdir -p $(OBJDIR)

# will never try to compile HDR or any other prequesite specified after `%.c`.
# this is because the `%.o` and matched against all .c-files in the current dir.
$(OBJDIR)/%.o: %.cpp $(HDR) | $(OBJDIR)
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

_test: $(SRC) $(HDR) _test.cpp
	$(CPP) $(CFLAGS) -g -o _test $(SRC) _test.cpp
	./_test

TEST_DIR = tests
TEST_SRCS_BASE = btc_tests.cpp test_utils.cpp
TEST_SRCS_FILES = CSVParser_tests.cpp Date_tests.cpp CSVTable_tests.cpp
TEST_SRCS = $(patsubst %.cpp,$(TEST_DIR)/%.cpp,$(TEST_SRCS_BASE))
TEST_SRCS += $(patsubst %.cpp,$(TEST_DIR)/%.cpp,$(TEST_SRCS_FILES))
TESTHDR = $(TEST_DIR)/all_tests.hpp
tests: $(TEST_SRCS) $(SRC)
	$(CPP) $(CFLAGS) -I. -o btc_tests $^
	./btc_tests

.PHONY: all clean fclean re bear run valgrind _test tests
