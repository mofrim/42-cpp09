/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 14:31:30 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/09 15:06:52 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "PmergeMe.hpp"
#include "Utils.hpp"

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

  Utils::dbgPrint("_parseValidateInput", "_size: " + Utils::toString(_size));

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
