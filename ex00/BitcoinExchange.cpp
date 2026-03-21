/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:55 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/20 10:01:20 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include "CSVParser.hpp"

#include <iostream>
#include <string>

// --------------------------------=[ OCF ]=-------------------------------- //

BitcoinExchange::BitcoinExchange()
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
{
  (void)other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
  (void)other;
  return (*this);
}

BitcoinExchange::~BitcoinExchange()
{}

// ------------------------------=[ OCF end ]=------------------------------ //

BitcoinExchange::BitcoinExchange(InFile& dbFile, InFile& dataFile)
{
  _printFile(dbFile);
  std::cout << "----------" << std::endl;
  _printFile(dataFile);
}

void BitcoinExchange::_printFile(InFile& file)
{
  std::string line;
  while (!std::getline(file.getFile(), line).eof() || !file.good()) {
    std::cout << "got line: " << line << std::endl;
  }
}

void BitcoinExchange::printValues() const
{
  std::cout << "TBD" << std::endl;
}

// void BitcoinExchange::_parseDB(std::fstream& file)
// {
//   CSVParser parser(file);
// }
