/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:14 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 15:25:36 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include "InFile.hpp"
#include "constants.hpp"

#include <cstdlib>
#include <cstring>
#include <iostream>

int main(int ac, char **av)
{

  if (ac == 1) {
    std::cout << "Error: could not open file." << std::endl;
    return EXIT_FAILURE;
  }

  InFile      dbFile;
  std::string dbFname;

  if (ac == 4 && !strcmp(av[2], "-d")) {
    dbFile.setFile(av[3]);
    dbFname = av[3];
  }
  else {
    dbFile.setFile("data.csv");
    dbFname = "data.csv";
  }

  if (!dbFile.good()) {
    std::cout << "Error: could not open db-file '" << dbFname << "'!"
              << std::endl;
    return EXIT_FAILURE;
  }

  InFile dataFile(av[1]);
  if (!dataFile.good()) {
    std::cout << "Error: could not open file." << std::endl;
    return EXIT_FAILURE;
  }

  BitcoinExchange btc(dbFile);

  if (btc.init() == KO)
    return EXIT_FAILURE;

  if (btc.processData(dataFile) == KO)
    return EXIT_FAILURE;

  return EXIT_SUCCESS;
}
