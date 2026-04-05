/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 14:09:39 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/05 15:44:35 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

#include <cstdlib>
#include <iostream>

int main(int ac, char **av)
{
  if (ac == 1)
    return EXIT_SUCCESS;

  if (ac > 2)
    return EXIT_FAILURE;

  RPN rpn;

  if (rpn.parseStr(av[1]) == KO) {
    std::cout << "Error" << std::endl;
    return EXIT_FAILURE;
  }

  if (rpn.printResult() == KO) {
    std::cout << "Error" << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
