/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:38 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 15:11:19 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include "Utils.hpp"

#include <algorithm>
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
    const size_t& i, const size_t& pairSize, std::vector<u32>& vec)
{
  u32 tmp;
  for (size_t k = 0; k < pairSize; k++) {
    tmp                   = vec[i - k];
    vec[i - k]            = vec[i - pairSize - k];
    vec[i - pairSize - k] = tmp;
  }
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

// gimme the idx of the larger number, and all params specifying how big an elem
// at the current depth is, and i print you the elem, surrounded by brackets
void _printElem(std::vector<u32>& vec, size_t idx, size_t pairSize)
{
  std::cout << "(";
  for (size_t i = 1; i <= pairSize; i++)
    std::cout << vec[idx - pairSize + i] << (i + 1 <= pairSize ? " " : "");
  std::cout << ")";
}

void _copyElem(
    std::vector<u32>& src, std::vector<u32>& dest, size_t idx, size_t pairSize)
{
  for (size_t i = 1; i <= pairSize; i++)
    dest.push_back(src[idx - pairSize + i]);
}

// the insertion algorithm using my version of binary-search which is not using
// the `middle` number but the `right` number as the target, which somehow felt
// more logic to me.
// all the calculations involving `elemSize` exist to take the variable size of
// an `elem` into account.
void PmergeMe::_binaryInsert(std::vector<u32>& vec,
    size_t                                     idx,
    size_t                                     mainIdx,
    std::vector<u32>&                          mc,
    size_t                                     elemSize,
    bool                                       isHighestIdxElem)
{
  size_t l      = elemSize - 1;
  size_t r      = mainIdx;
  size_t target = 0;
  size_t m      = 0;
  while (l < r) {
    m = l + ((r - l) / (2 * elemSize)) * elemSize;
    if (_lessThan(vec[idx], mc[m]))
      r = m;
    else
      l = m + elemSize;
  }

  // only if we are trying to insert the the elem with the highest index check
  // _and_ the target value would be the last elem in the chain, check if we
  // ware greater than that. this is bc, only the elem with the highest idx can
  // be a left-over elem which might be greater than anything in the main-chain
  // so far.
  if (isHighestIdxElem && r == mainIdx)
    target = r + (_lessThan(mc[r], vec[idx])) * elemSize;
  else
    target = r;

  // std::vector::insert inserts elements _before_ the specified position
  // as we have localized the leading number of a pair we have to skip back to
  // the smaller end of an element. i.e. in index calculus `- elemSize + 1`
  for (size_t i = 0; i < elemSize; i++) {
    mc.insert(mc.begin() + target - elemSize + 1, vec[idx - i]);
  }
}

// returns a vector containing the sequence of indices following the
// jakobsthal-ordering. the b_t_k from the book. the magical calculation
//
//    (j-1) * pairSize + elemSize - 1
//
// maps the determined theoretical idx to the matching idx in the current main
// container (not the main-chain!) and makes it point to the "larger" which is
// important one for the comparisons.
std::vector<size_t> PmergeMe::_getQueueIndices(
    size_t maxIdx, size_t pairSize, size_t elemSize)
{
  std::vector<size_t> qidxs;
  size_t              i             = 2;
  bool                maxIdxReached = false;

  while (!maxIdxReached) {
    std::vector<size_t> idxs;
    for (size_t j = _jakobsthal(i - 1) + 1; j <= _jakobsthal(i); j++) {
      if (j > maxIdx) {
        maxIdxReached = true;
        break;
      }
      idxs.push_back((j - 1) * pairSize + elemSize - 1);
    }
    for (std::vector<size_t>::reverse_iterator rit = idxs.rbegin();
        rit != idxs.rend();
        rit++)
      qidxs.push_back(*rit);
    i++;
  }
  return qidxs;
}

void PmergeMe::_fordJohnson(u32 depth, std::vector<u32>& vec)
{
  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")", "");
  Utils::dbgPrintConti(vec);
  size_t pairSize = pow(2, depth);

  if (pairSize > vec.size())
    return;

  size_t elemSize = pow(2, depth - 1);

  // ------=[ (i)  the first step in the algorithm: swap inside pairs ]=----- //

  for (size_t i = pairSize - 1; i < _size; i += pairSize)
    if (_lessThan(_vecNums[i], _vecNums[i - elemSize]))
      _pairSwap(i, elemSize, vec);

  // --------------------------=[ (ii)  recursion ]=------------------------- //

  _fordJohnson(depth + 1, vec);

  // --------=[ (iii)  the real thing where, all the magic happens ]=-------- //

  size_t numOfPairs      = vec.size() / pairSize;
  size_t leftOverElems   = (vec.size() % pairSize) / elemSize;
  size_t sizeOfQueue     = numOfPairs - 1 + leftOverElems;
  size_t sizeOfMainChain = numOfPairs + 1;

  // if there is no full elem in the queue -> go up one depth-level
  if (sizeOfQueue == 0)
    return;

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "numOfPairs = " + Utils::toString(numOfPairs) +
          ", elemSize = " + Utils::toString(elemSize) +
          ", pairSize = " + Utils::toString(pairSize) +
          ", leftOverElems = " + Utils::toString(leftOverElems));

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "sizeOfMainChain = " + Utils::toString(sizeOfMainChain) +
          ", sizeOfQueue = " + Utils::toString(sizeOfQueue));

  // DEBUG: print the main-chain AND the queue
  if (DEBUG) {
    std::cout << "The Main-Chain:\n  ";
    size_t a_max = (sizeOfMainChain - 1) * pairSize;
    for (size_t i = elemSize - 1; i < a_max;) {
      _printElem(vec, i, elemSize);
      if (i < pairSize - 1)
        i += elemSize;
      else
        i += pairSize;
    }
    std::cout << std::endl;

    std::cout << "The Queue:\n  ";
    if (sizeOfQueue == 0)
      std::cout << "(null)";
    for (size_t i = pairSize + elemSize - 1; i < _size; i += pairSize)
      _printElem(vec, i, elemSize);
    std::cout << std::endl;
  }

  // construct the main-chain
  std::vector<u32> mainChain;
  size_t           a_max = (sizeOfMainChain - 1) * pairSize;
  for (size_t i = elemSize - 1; i < a_max;) {
    _copyElem(vec, mainChain, i, elemSize);
    if (i < pairSize - 1)
      i += elemSize;
    else
      i += pairSize;
  }

  Utils::dbgPrint(
      "fj depth(" + Utils::toString(depth) + ")", "mainChain before sorting:");
  Utils::dbgPrintConti(mainChain);
  Utils::dbgPrint(
      "fj depth(" + Utils::toString(depth) + ")", "vec before sorting:");
  Utils::dbgPrintConti(vec);

  std::vector<size_t> qIndices =
      _getQueueIndices(numOfPairs + leftOverElems, pairSize, elemSize);

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "qIndices - real Jakobsthal nums:");
  Utils::dbgPrintConti(qIndices);

  // construct a vector containing the corresponding lead-numbers to the
  // qIndices. that is the a_i's for the b_i's we have in our queue. pay
  // attention to not include left-over elems which will not have a
  // corresponding a_i!
  std::vector<u32> qCorrespondants;
  size_t           qMax = *std::max_element(qIndices.begin(), qIndices.end());
  for (std::vector<size_t>::iterator it = qIndices.begin();
      it != qIndices.end();
      it++)
  {
    if (*it == qMax && leftOverElems)
      continue;
    qCorrespondants.push_back(vec[*it + elemSize]);
  }

  Utils::dbgPrint(
      "fj depth(" + Utils::toString(depth) + ")", "qCorrepsondants:");
  Utils::dbgPrintConti(qCorrespondants);

  // here starts the main algorithm which is inserting the elems from the queue
  // into the main-chain. a little hacky is the location of the corresponding
  // main-chain elem in order to reduce number of comparisons. so, possibly...
  //
  // TODO: find a way to to locate the corresponding elem in the main-chain
  // without comparisons :|
  std::vector<size_t>::iterator queueIdx = qIndices.begin();
  std::vector<u32>::iterator    corresp  = qCorrespondants.begin();
  while (queueIdx != qIndices.end()) {
    int prevComps = _compCounter;
    if (*queueIdx == qMax && leftOverElems)
      _binaryInsert(
          vec, *queueIdx, mainChain.size() - 1, mainChain, elemSize, true);
    else {
      size_t mainIdx = mainChain.size() - 1;
      for (size_t i = 0; i < mainChain.size(); i++) {
        if (mainChain[i] == *corresp)
          mainIdx = i;
      }
      _binaryInsert(vec, *queueIdx, mainIdx, mainChain, elemSize, false);
      corresp++;
    }

    queueIdx++;
    Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
        "Comps done: " + Utils::toString(_compCounter - prevComps));
  }

  // fill in the now sorted elems into the container
  for (size_t i = 0; i < mainChain.size(); i++)
    vec[i] = mainChain[i];

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "Num of Comparisons at the end of this level: " +
          Utils::toString(_compCounter));
}
