/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe-FJ.tpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:42:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/15 17:18:49 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "PmergeMe.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>

// returns a vector containing the sequence of indices following the
// jakobsthal-ordering. the b_t_k from the book. the magical calculation
//
//    (j-1) * pairSize + elemSize - 1
//
// maps the determined theoretical idx to the matching idx in the current main
// container (not the main-chain!) and makes it point to the "larger" which is
// important one for the comparisons.
template < template <typename, typename> class T>
T<size_t, std::allocator<size_t> > PmergeMe::_getQueueIndices(
    size_t maxIdx, size_t pairSize, size_t elemSize)
{
  T<size_t, std::allocator<size_t> > qidxs;
  size_t                             i             = 2;
  bool                               maxIdxReached = false;

  while (!maxIdxReached) {
    T<size_t, std::allocator<size_t> > idxs;
    for (size_t j = _jakobsthal(i - 1) + 1; j <= _jakobsthal(i); j++) {
      if (j > maxIdx) {
        maxIdxReached = true;
        break;
      }
      idxs.push_back((j - 1) * pairSize + elemSize - 1);
    }
    for (typename T<size_t, std::allocator<size_t> >::reverse_iterator rit =
             idxs.rbegin();
        rit != idxs.rend();
        rit++)
      qidxs.push_back(*rit);
    i++;
  }
  return qidxs;
}

// the insertion algorithm using my version of binary-search which is not using
// the `middle` number but the `right` number as the target, which somehow felt
// more logic to me.
// all the calculations involving `elemSize` exist to take the variable size of
// an `elem` into account.
template <typename T >
void PmergeMe::_binaryInsert(T& vec,
    size_t                      idx,
    size_t                      mainIdx,
    T&                          mc,
    size_t                      elemSize,
    bool                        isHighestIdxElem)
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
};

template <template <typename, typename> class T>
void PmergeMe::_fordJohnson(T<u32, std::allocator<u32> >& arr, u32 depth)
{
  size_t pairSize = pow(2, depth);

  if (pairSize > arr.size())
    return;

  size_t elemSize = pow(2, depth - 1);

  // ------=[ (i)  the first step in the algorithm: swap inside pairs ]=----- //

  for (size_t i = pairSize - 1; i < _size; i += pairSize)
    if (_lessThan(_vecNums[i], _vecNums[i - elemSize]))
      _pairSwap(i, elemSize, arr);

  // --------------------------=[ (ii)  recursion ]=------------------------- //

  _fordJohnson(arr, depth + 1);

  // --------=[ (iii)  the real thing where, all the magic happens ]=-------- //

  size_t numOfPairs      = arr.size() / pairSize;
  size_t leftOverElems   = (arr.size() % pairSize) / elemSize;
  size_t sizeOfQueue     = numOfPairs - 1 + leftOverElems;
  size_t sizeOfMainChain = numOfPairs + 1;

  // if there is no full elem in the queue -> go up one depth-level
  if (sizeOfQueue == 0)
    return;

  // construct the main-chain
  T<u32, std::allocator<u32> > mainChain;
  size_t                       a_max = (sizeOfMainChain - 1) * pairSize;
  for (size_t i = elemSize - 1; i < a_max;) {
    _copyElem(arr, mainChain, i, elemSize);
    if (i < pairSize - 1)
      i += elemSize;
    else
      i += pairSize;
  }

  // TODO: maybe make most of those variables class private members. or design a
  // struct to carry them along more efficiently
  T<size_t, std::allocator<size_t> > qIndices =
      _getQueueIndices<T>(numOfPairs + leftOverElems, pairSize, elemSize);

  // construct a vector containing the corresponding lead-numbers to the
  // qIndices. that is the a_i's for the b_i's we have in our queue. pay
  // attention to not include left-over elems which will not have a
  // corresponding a_i!
  T<u32, std::allocator<u32> > qCorrespondants;
  size_t qMax = *std::max_element(qIndices.begin(), qIndices.end());
  for (typename T<size_t, std::allocator<size_t> >::iterator it =
           qIndices.begin();
      it != qIndices.end();
      it++)
  {
    if (*it == qMax && leftOverElems)
      continue;
    qCorrespondants.push_back(arr[*it + elemSize]);
  }

  // here starts the main algorithm which is inserting the elems from the queue
  // into the main-chain. a little hacky is the location of the corresponding
  // main-chain elem in order to reduce number of comparisons. so, possibly...
  //
  // TODO: find a way to locate the corresponding elem in the main-chain
  // without comparisons :|
  typename T<size_t, std::allocator<size_t> >::iterator queueIdx =
      qIndices.begin();
  typename T<u32, std::allocator<u32> >::iterator corresp =
      qCorrespondants.begin();
  while (queueIdx != qIndices.end()) {
    if (*queueIdx == qMax && leftOverElems)
      _binaryInsert(
          arr, *queueIdx, mainChain.size() - 1, mainChain, elemSize, true);
    else {
      size_t mainIdx = mainChain.size() - 1;
      for (size_t i = 0; i < mainChain.size(); i++) {
        if (mainChain[i] == *corresp)
          mainIdx = i;
      }
      _binaryInsert(arr, *queueIdx, mainIdx, mainChain, elemSize, false);
      corresp++;
    }
    queueIdx++;
  }

  // fill in the now sorted elems into the container
  for (size_t i = 0; i < mainChain.size(); i++)
    arr[i] = mainChain[i];
};
