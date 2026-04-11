/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 16:38:24 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/11 17:24:57 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include "Utils.hpp"

#include <iostream>

int main(int ac, char **av)
{
  if (ac == 1) {
    std::cout << "gimme sth to sort, plz! " << std::endl;
    return 0;
  }

  Utils::dbgPrint("main", "ac: " + Utils::toString(ac));

  PmergeMe pm(ac - 1, av + 1);

  if (pm.mergeInsertSort() == KO)
    return EXIT_FAILURE;
  pm.printBefore();
  pm.printAfter();
  pm.printTime(VEC);
  // pm.printTime(DEQ);
  // pm.printCompCounter();
  // pm.printJakobsthal(25);
  return 0;
}
