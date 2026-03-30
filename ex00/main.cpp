/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:14 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 16:28:47 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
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

  BitcoinExchange btc(dbFile);

  if (!btc.init())
    return 1;

  return 0;
}
