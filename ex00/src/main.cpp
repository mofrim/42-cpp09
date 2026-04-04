/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:14 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 10:55:58 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "BitcoinExchange.hpp"
#include "InFile.hpp"

#include <cstring>
#include <iostream>

int main(int ac, char **av)
{

  if (ac == 1) {
    std::cout << "Error: could not open file." << std::endl;
    return 1;
  }

  InFile dbFile;

  if (ac == 4 && !strcmp(av[2], "-d")) {
    dbFile.setFile(av[3]);
    if (!dbFile.good()) {
      std::cout << "Error: could not open db-file '" << av[3] << "'!"
                << std::endl;
      return 1;
    }
  }

  InFile dataFile(av[1]);
  if (!dataFile.good()) {
    std::cout << "Error: could not open file." << std::endl;
    return 1;
  }

  BitcoinExchange btc(dbFile);

  if (btc.init() == -1)
    return 1;

  if (btc.processData(dataFile) == -1)
    return 1;

  return 0;
}
