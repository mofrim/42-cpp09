/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:14 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/21 14:17:51 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include "Date.hpp"
#include "InFile.hpp"

#include <iostream>

int main(int ac, char **av)
{

  if (ac != 2) {
    std::cout << "Error: could not open file." << std::endl;
    return 1;
  }

  InFile dbFile("data.csv");
  if (!dbFile.good()) {
    std::cout << "Error: could not open db-file './data.csv'." << std::endl;
    return 1;
  }

  InFile dataFile(av[1]);
  if (!dataFile.good()) {
    std::cout << "Error: could not open file." << std::endl;
    return 1;
  }

  // BitcoinExchange btc(dbFile, dataFile);
  // btc.printValues();

  Date miep("1999-12-31");

  std::cout << "miep: " << miep.getDateStr() << std::endl;

  return 0;
}
