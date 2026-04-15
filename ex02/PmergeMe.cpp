/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:38 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/15 17:28:37 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <cerrno>
#include <climits>
#include <cmath>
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
PmergeMe::PmergeMe(int size, char **args):
  _size(size), _args(args), _compCounter(0)
{}

// ---------------------------=[ Other stuff... ]=--------------------------- //

void PmergeMe::printTime(e_contiTypes conti) const
{
  std::cout << "Time to process a range of " << _size << " elements with "
            << (conti == VEC ? "std::vector" : "std::deque") << ": "
            << std::fixed << std::setprecision(6)
            << (conti == VEC ? _timeVec : _timeDeq) << " ms" << std::endl;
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
// void PmergeMe::printAfter() const
// {
//   std::cout << "After: ";
//   for (size_t i = 0; i < _size; i++)
//     std::cout << _deqNums[i] << (i != _size - 1 ? " " : "");
//   std::cout << std::endl;
// }

void PmergeMe::printCompCounter() const
{
  std::cout << "Comparisons: " << _compCounter << std::endl;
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

// ----------------------=[ where the magic happens ]=---------------------- //

bool PmergeMe::mergeInsertSort()
{
  _startClock = clock();
  if (_parseValidateInput(_vecNums) == KO)
    return KO;
  _fordJohnson(_vecNums);
  _endClock = clock();
  _timeVec  = ((float)(_endClock - _startClock) / CLOCKS_PER_SEC) * 1000;
  // _startClock = clock();
  // _parseValidateInput(_deqNums);
  // _compCounter = 0;
  // _fordJohnson(_deqNums);
  // _endClock = clock();
  // _timeDeq  = ((float)(_endClock - _startClock) / CLOCKS_PER_SEC) * 1000;
  return OK;
}

// the magical mystical Jakobsthal sequence
u32 PmergeMe::_jakobsthal(const u32& k) const
{
  return (pow(2, k + 1) + pow(-1, k)) / 3;
}

// simple function for printing the jakobstahl-sequence up to param
void PmergeMe::printJakobsthal(const u32& k) const
{
  for (u32 i = 0; i <= k; i++)
    std::cout << "jakobsthal[" << i << "] = " << _jakobsthal(i) << std::endl;
}
