/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:38 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/09 15:06:43 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <cerrno>
#include <climits>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdlib.h>
#include <string.h>

// --------------------------------=[ OCF ]=-------------------------------- //

PmergeMe::PmergeMe(): _size(0), _args(NULL)
{}

PmergeMe::PmergeMe(const PmergeMe& other)
{
  (void)other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
  (void)other;
  return (*this);
}

PmergeMe::~PmergeMe()
{}

// -------------------------=[ the only ctor used ]=------------------------- //

// please run PmergeMe::checkInput() before instantiation of any class object.
PmergeMe::PmergeMe(int size, char **args): _size(size), _args(args)
{}

// ---------------------------=[ Other stuff... ]=--------------------------- //

void PmergeMe::printTime(e_contiTypes conti) const
{
  std::cout << "Time to process a range of " << _size - 1 << " elements with "
            << (conti == VEC ? "std::vector" : "std::deque") << ": "
            << std::fixed << std::setprecision(6)
            << (conti == VEC ? _timeVec : _timeDeq) << " ms" << std::endl;
}

// the main function where all the magic happens
bool PmergeMe::mergeInsertSort()
{
  _startClock = clock();
  if (_parseValidateInput(_vecNums) == KO)
    return KO;
  _endClock = clock();
  _timeVec  = ((float)(_endClock - _startClock) / CLOCKS_PER_SEC) * 1000;
  return OK;
}

void PmergeMe::printBefore() const
{
  std::cout << "Before: ";
  for (size_t i = 0; i < _size; i++)
    std::cout << _args[i] << (i != _size - 1 ? " " : "");
  std::cout << std::endl;
}

// only printing the vector here, as deque should contain the same.
void PmergeMe::printAfter() const
{
  std::cout << "After: ";
  for (size_t i = 0; i < _size; i++)
    std::cout << _vecNums[i] << (i != _size - 1 ? " " : "");
  std::cout << std::endl;
}

bool PmergeMe::_isPosInt(char *nstr)
{
  char *p = nstr;
  if ((strlen(p) > 1 && *p == '0') || strlen(p) == 0)
    return KO;
  while (*p) {
    if (!isdigit(*p))
      return KO;
    p++;
  }
  long int num = strtol(nstr, NULL, 0);
  if ((num == LONG_MAX || num == LONG_MIN) && errno == ERANGE)
    return KO;
  if (num > std::numeric_limits<int>::max())
    return KO;
  return OK;
}
