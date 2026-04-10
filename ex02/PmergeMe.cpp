/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:38 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/10 18:02:34 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

#include <cerrno>
#include <climits>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdint.h>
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
  std::cout << "Time to process a range of " << _size - 1 << " elements with "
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

void PmergeMe::printCompCounter() const
{
  std::cout << "_compCounter: " << _compCounter << std::endl;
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
  _fordJohnson(1, _vecNums);
  // _insertionSort();
  _endClock = clock();
  _timeVec  = ((float)(_endClock - _startClock) / CLOCKS_PER_SEC) * 1000;
  return OK;
}

void PmergeMe::_pairSwap(
    const size_t& i, const size_t& pairDist, std::vector<u32>& vec)
{
  u32 tmp;
  for (size_t k = 0; k < pairDist; k++) {
    tmp                   = vec[i - k];
    vec[i - k]            = vec[i - pairDist - k];
    vec[i - pairDist - k] = tmp;
  }
}

// the magical mystical Jakobsthal sequence
// NOTE: actually it is (2^n - (-1)^n)/3 which yields a zero for n = 0. but we
// will see what fits better for the code.
u32 PmergeMe::_jakobsthal(const u32& k) const
{
  // return (pow(2, k + 1) + pow(-1, k)) / 3;
  return (pow(2, k) - pow(-1, k)) / 3;
}

void PmergeMe::printJakobsthal(const u32& k) const
{
  for (u32 i = 0; i <= k; i++)
    std::cout << "jakobsthal[" << i << "] = " << _jakobsthal(i) << std::endl;
}

void PmergeMe::_fordJohnson(u32 depth, std::vector<u32>& vec)
{
  size_t step = pow(2, depth);

  if (step > vec.size())
    return;

  size_t pairDist = pow(2, depth - 1);

  for (size_t i = step - 1; i < _size; i += step)
    if (_lessThan(_vecNums[i], _vecNums[i - pairDist]))
      _pairSwap(i, pairDist, vec);

  Utils::dbgPrint("fj", "depth: " + Utils::toString(depth));
  Utils::dbgPrintConti(vec);

  _fordJohnson(depth + 1, vec);

  // binary insertion means: in a already sorted list you can find the pos of a
  // to-be-sorted-in elem by comparing with the middle elem and then choossing
  // right or left branch for recursing into

  size_t numOfPairs      = vec.size() / step;
  size_t leftOver        = (vec.size() % step) / pairDist;
  size_t sizeOfQueue     = numOfPairs - 1 + leftOver;
  size_t sizeOfMainChain = numOfPairs + 1;
  u32    jakobsthalDiff = _jakobsthal(numOfPairs) - _jakobsthal(numOfPairs - 1);

  Utils::dbgPrint("fj",
      "numOfPairs = " + Utils::toString(numOfPairs) + " @ depth = " +
          Utils::toString(depth) + ", step = " + Utils::toString(step) +
          ", jakDiff = " + Utils::toString(jakobsthalDiff));
  Utils::dbgPrint("fj", "pairDist: " + Utils::toString(pairDist));

  Utils::dbgPrint("fj",
      "sizeOfMainChain: " + Utils::toString(sizeOfMainChain) +
          ", sizeOfQueue: " + Utils::toString(sizeOfQueue));

  // every pair is sorted. so we now have to find the main_chain. the main chain
  // consists of every max-elem-index

  // print main-chain
  // if (DEBUG) {
  //   std::cout << "The main-chain:\n  ";
  //   for (size_t i = 0; i < sizeOfMainChain * pairDist; i++) {
  //     if (i == 0)
  //       std::cout << "(";
  //     std::cout << vec[i];
  //     if ((i + 1) % pairDist == 0)
  //       std::cout << ")(";
  //     else
  //       std::cout << " ";
  //   }
  //   std::cout << ")" << std::endl;
  // }
  if (DEBUG) {
    size_t a_max = (sizeOfMainChain - 1) * step;
    std::cout << "The main-chain:\n  ";
    for (size_t i = 0; i < a_max;) {
      if (i == 0)
        std::cout << "(";

      std::cout << vec[i];

      if ((i + 1) % pairDist == 0 && i + pairDist < a_max)
        std::cout << ")(";
      else if ((i + 1) % pairDist == 0 && i + pairDist >= a_max)
        std::cout << ")";
      else
        std::cout << " ";

      if (i < step - 1)
        i++;
      else
        i += step;
    }
    std::cout << std::endl;
  }
}

void PmergeMe::_insertionSort()
{
  Utils::dbgPrintConti(_vecNums);
  for (size_t i = 1; i < _vecNums.size(); i++) {
    for (size_t j = i; j > 0; j--)
      if (_lessThan(_vecNums[j], _vecNums[j - 1]))
        std::swap(_vecNums[j - 1], _vecNums[j]);
  }
}
