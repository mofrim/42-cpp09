/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:37:38 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/13 17:20:07 by fmaurer          ###   ########.fr       */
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
// NOTE: actually it is (2^n - (-1)^n)/3 which yields a zero for n = 0. but we
// will see what fits better for the code.
u32 PmergeMe::_jakobsthal(const u32& k) const
{
  return (pow(2, k + 1) + pow(-1, k)) / 3;
  // return (pow(2, k) - pow(-1, k)) / 3;
}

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

// main resource: https://en.wikipedia.org/wiki/Binary_search
// FIXME: this is not yet optimal and i would really like to understand what is
// exactly going on here. for now it works, but i am pretty sure we can avoid
// the final comparison
void PmergeMe::_binaryInsert(std::vector<u32>& vec,
    size_t                                     idx,
    std::vector<u32>&                          mc,
    size_t                                     elemSize,
    bool                                       first)
{
  size_t l      = elemSize - 1;
  size_t r      = mc.size() - 1;
  size_t target = 0;
  size_t m      = 0;
  while (l < r) {
    m = l + ((r - l) / (2 * elemSize)) * elemSize;
    Utils::dbgPrint("_binaryInsert",
        "l = " + Utils::toString(l) + ", m = " + Utils::toString(m) +
            ", r = " + Utils::toString(r) + ", idx = " + Utils::toString(idx) +
            ", vec[idx] = " + Utils::toString(vec[idx]));
    // if (vec[idx] < mc[m] ) {
    if (_lessThan(vec[idx], mc[m])) {
      Utils::dbgPrint("_binaryInsert",
          "mc[m] = " + Utils::toString(mc[m]) + ", vec[idx] = " +
              Utils::toString(vec[idx]) + ", m = " + Utils::toString(m));
      r = m;
    }
    else
      l = m + elemSize;
  }

  // HACK:
  // FIXME: should normally be clear from the way intervalls are partitioned
  // QUESTION: shouldn't this be + elemSize maybe? or (vec[idx] > mc[r] && r ==
  // mc.size() - 1)

  // if (r == elemSize - 1 || r != mc.size() - 1)
  //   target = r;
  // else
  //   target = r + (_lessThan(mc[r], vec[idx])) * elemSize;
  if (first && r == mc.size() - 1)
    target = r + (_lessThan(mc[r], vec[idx])) * elemSize;
  else
    target = r;

  Utils::dbgPrint("_binaryInsert", "targetIdx = " + Utils::toString(target));

  // std::vector::insert inserts elements _before_ the specified position
  // as we have localized the leading number of a pair we have to skip back to
  // the smaller end of an element. i.e. in index calculus
  for (size_t i = 0; i < elemSize; i++)
    mc.insert(mc.begin() + target - elemSize + 1, vec[idx - i]);
  Utils::dbgPrint("_binaryInsert", "mainchain after insert:");
  Utils::dbgPrintConti(mc);
  Utils::dbgPrint("_binaryInsert",
      "Number of Comparisons: " + Utils::toString(_compCounter));
}

// returns a vector containing the sequence of indices following the
// jakobsthal-ordering. the b_t_k from the book.
// the magical calculation
//
//    (j-1) * pairSize + elemSize - 1
//
// maps the determined theoretical idx to the matching idx in the current
// main container and makes it point to the "larger" which is important one
// for the comparisons
// std::vector<size_t> PmergeMe::_getQueueIndices(
//     size_t maxIdx, size_t pairSize, size_t elemSize)
// {
//   size_t n = maxIdx;
//   Utils::dbgPrint("_getQueueIndices", "maxIdx = " + Utils::toString(maxIdx));
//   while (_jakobsthal(n) > maxIdx)
//     n--;
//   std::vector<size_t> idx;
//   Utils::dbgPrint("_getQueueIndices", "n = " + Utils::toString(n));
//   for (size_t i = 2; i <= n + 1; i++)
//     for (size_t j = _jakobsthal(i); j > _jakobsthal(i - 1); j--) {
//       if (j <= maxIdx) {
//         Utils::dbgPrint("_getQueueIndices", "j = " + Utils::toString(j));
//         idx.push_back((j - 1) * pairSize + elemSize - 1);
//       }
//       std::cout << "j: " << j << "maxIdx: " << maxIdx << std::endl;
//     }
//   return idx;
// }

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
  Utils::dbgPrintConti(vec);
  size_t pairSize = pow(2, depth);

  if (pairSize > vec.size())
    return;

  size_t elemSize = pow(2, depth - 1);

  for (size_t i = pairSize - 1; i < _size; i += pairSize)
    if (_lessThan(_vecNums[i], _vecNums[i - elemSize]))
      _pairSwap(i, elemSize, vec);

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "Num of Comparisons after swap: " + Utils::toString(_compCounter));
  Utils::dbgPrint("fj", "depth: " + Utils::toString(depth));

  _fordJohnson(depth + 1, vec);

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "Num of Comparisons after recursion: " + Utils::toString(_compCounter));

  // floor(n/2)
  size_t numOfPairs = vec.size() / pairSize;

  // ceil(n/2)
  size_t numOfPairsCeil  = ceil((float)vec.size() / pairSize);
  size_t leftOverNums    = vec.size() % elemSize;
  size_t leftOverElems   = (vec.size() % pairSize) / elemSize;
  size_t sizeOfQueue     = numOfPairs - 1 + leftOverElems;
  size_t sizeOfMainChain = numOfPairs + 1;

  // if there is no full elem in the queue -> go up one depth-level
  if (sizeOfQueue == 0) {
    Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")", "");
    return;
  }

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "numOfPairs = " + Utils::toString(numOfPairs) +
          ", numOfPairsCeil = " + Utils::toString(numOfPairsCeil) +
          ", elemSize = " + Utils::toString(elemSize) +
          ", pairSize = " + Utils::toString(pairSize) +
          ", leftOverElems = " + Utils::toString(leftOverElems) +
          ", leftOverNums = " + Utils::toString(leftOverNums));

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

  // now...
  // - take an elem from the queue (following jakobsthal ordering)
  // - insert it into main-chain
  // - update main-chain info in order to respect the new member 😬
  //
  // ... well i think from here on it will be hard to work completely in-place.
  // maybe i need to keep track of the last idx of any insertable elem. bc, the
  // container up to this idx will only be re-arranged. meaning: i can work with
  // a completely new container copy at first containining the initial
  // main-chain, but then grows as queue-elems get inserted, finally i can
  // overwrite _vecNums starting from the begin with the final main-chain after
  // each step. elems, that are not in the queue won't be touched and are always
  // at the end.

  // prepare the main-chain
  std::vector<u32> mainChain;
  size_t           a_max = (sizeOfMainChain - 1) * pairSize;
  for (size_t i = elemSize - 1; i < a_max;) {
    _copyElem(vec, mainChain, i, elemSize);
    if (i < pairSize - 1)
      i += elemSize;
    else
      i += pairSize;
  }
  Utils::dbgPrint("fj", "mainChain before sorting:");
  Utils::dbgPrintConti(mainChain);
  Utils::dbgPrint("fj", "vec before sorting:");
  Utils::dbgPrintConti(vec);

  // -------------------=[   do the funky jakobsthal algo ]=-------------------

  // TODO: maybe make most of those variables class private members. or design a
  // struct to carry them along more efficiently
  std::vector<size_t> qIndices =
      _getQueueIndices(numOfPairs + leftOverElems, pairSize, elemSize);

  Utils::dbgPrint("fj", "qIndices:");
  Utils::dbgPrintConti(qIndices);

  std::vector<size_t>::iterator idx = qIndices.begin();
  while (idx != qIndices.end()) {
    if (*idx == *std::max_element(qIndices.begin(), qIndices.end()))
      _binaryInsert(vec, *idx, mainChain, elemSize, true);
    else
      _binaryInsert(vec, *idx, mainChain, elemSize, false);
    idx++;
  }

  Utils::dbgPrint("fj", "mainChain after sorting:");
  Utils::dbgPrintConti(mainChain);

  for (size_t i = 0; i < mainChain.size(); i++)
    vec[i] = mainChain[i];

  Utils::dbgPrint("fj depth(" + Utils::toString(depth) + ")",
      "Num of Comparisons at the end of this level: " +
          Utils::toString(_compCounter));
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
