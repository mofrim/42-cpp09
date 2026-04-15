/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe-Utils.tpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 14:31:30 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/15 16:12:19 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "PmergeMe.hpp"

#include <cstdlib>
#include <iostream>
#include <set>

// using the set-container here in order to keep track of possible duplicate
// items.
template <typename T>
bool PmergeMe::_parseValidateInput(T& conti)
{
  std::set<unsigned int> controlSet;
  unsigned int           val;

  for (size_t i = 0; i < _size; i++) {
    if (!_isPosInt(_args[i])) {
      std::cout << "Error: invalid arg" << std::endl;
      return KO;
    }
    val = atoi(_args[i]);
    if (controlSet.insert(val).second == false) {
      std::cout << "Error: duplicate item" << std::endl;
      return KO;
    }
    conti.push_back(val);
  }
  return OK;
}

template <typename T>
bool PmergeMe::_lessThan(const T& a, const T& b)
{
  _compCounter++;
  if (a < b)
    return true;
  return false;
}

// gimme the idx of the larger number, and all params specifying how big an elem
// at the current depth is, and i print you the elem, surrounded by brackets
template <typename T >
void PmergeMe::_printElem(T& arr, size_t idx, size_t pairSize)
{
  std::cout << "(";
  for (size_t i = 1; i <= pairSize; i++)
    std::cout << arr[idx - pairSize + i] << (i + 1 <= pairSize ? " " : "");
  std::cout << ")";
};

template <typename T >
void PmergeMe::_copyElem(T& src, T& dest, size_t idx, size_t pairSize)
{
  for (size_t i = 1; i <= pairSize; i++)
    dest.push_back(src[idx - pairSize + i]);
};

template <typename T >
void PmergeMe::_pairSwap(const size_t& i, const size_t& pairSize, T& vec)
{
  u32 tmp;
  for (size_t k = 0; k < pairSize; k++) {
    tmp                   = vec[i - k];
    vec[i - k]            = vec[i - pairSize - k];
    vec[i - pairSize - k] = tmp;
  }
};
