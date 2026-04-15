/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:38:24 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/15 20:48:17 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// One major learning with this exercise certainly is, that you can do normal
// array-access with std::deque. There is no need to always use iterators. Also
// std::deque might be quicker for insertion at the beginning of the array, but
// it certainly isn't for insertion in the middle.

// At!
#include "PmergeMe.hpp"

#include <iostream>

int main(int ac, char **av)
{
  if (ac == 1) {
    std::cout << "gimme sth to sort, plz! " << std::endl;
    return 0;
  }

  PmergeMe pm(ac - 1, av + 1);

  if (pm.mergeInsertSort() == KO)
    return EXIT_FAILURE;
  pm.printBefore();
  pm.printAfter();
  pm.printTime(VEC);
  pm.printTime(DEQ);
  pm.printCompCounter();
  return 0;
}
