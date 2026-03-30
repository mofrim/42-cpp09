/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:55 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/23 14:17:30 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include "CSVParser.hpp"

#include <iostream>
#include <string>

// --------------------------------=[ OCF ]=-------------------------------- //

BitcoinExchange::BitcoinExchange():
  _dbFile(InFile("/dev/null")), _db(), _readyToProcessInput(false)
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& o)
{
  (void)o;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& o)
{
  (void)o;
  return (*this);
}

BitcoinExchange::~BitcoinExchange()
{}

// ------------------------------=[ OCF end ]=------------------------------ //

BitcoinExchange::BitcoinExchange(InFile& dbFile):
  _dbFile(dbFile), _db(), _readyToProcessInput(false)
{}

bool BitcoinExchange::init()
{
  if (!_dbFile.good()) {
    std::cout << "Error: could not open database file!" << std::endl;
    return false;
  }
  if (!_parseDB()) {
    std::cout << "Error: parsing database file failed!" << std::endl;
    return false;
  }
  _readyToProcessInput = true;
  return true;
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

bool BitcoinExchange::_parseDB()
{
  _db.setHeader(CSVParser::parseHeader(_dbFile, ','));
  std::cout << "_db.getHeader()[0]: " << _db.getHeader()[0] << std::endl;
  std::cout << "_db.getHeader()[1]: " << _db.getHeader()[1] << std::endl;

  return true;
}
