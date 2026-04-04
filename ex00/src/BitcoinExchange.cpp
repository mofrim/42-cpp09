/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:55 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 13:01:31 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include "CSVParser.hpp"
#include "constants.hpp"

#include <cstdlib>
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
    std::cout << "Error: could not read from db-file!" << std::endl;
    return KO;
  }
  if (!_parseDB()) {
    std::cout << "Error: parsing database file failed!" << std::endl;
    return KO;
  }
  _readyToProcessInput = true;
  return OK;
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
  try {
    _db.setHeader(CSVParser::parseHeader(_dbFile, ','));
  } catch (const CSVParser::HeaderException& e) {
    std::cout << "Caught exception while parsing DB-File header:\n"
              << e.what() << std::endl;
    return KO;
  }

  std::string line;
  size_t      line_cnt = 1;
  while (!std::getline(_dbFile.getFile(), line).eof()) {
    std::pair<Date, float> row;
    try {
      row = CSVParser::parseRow(line);
    } catch (const CSVParser::RowException& e) {
      std::cout << "Caught exception while parsing DB in line " << line_cnt
                << ":\n"
                << e.what() << std::endl;
      return KO;
    }
    _db.addRow(row.first, row.second);
    line_cnt++;
  }
  if (DEBUG)
    _db.print();
  return OK;
}

bool BitcoinExchange::processData(InFile& dataFile)
{
  if (!dataFile.good() || !_readyToProcessInput)
    return KO;

  std::map<int, std::string> header;
  try {
    header = CSVParser::parseHeader(dataFile, '|');
  } catch (const CSVParser::HeaderException& e) {
    return KO;
  }

  std::string line;
  while (!std::getline(dataFile.getFile(), line).eof())
    _processLine(line);

  return OK;
}

void BitcoinExchange::_processLine(const std::string& line)
{
  std::pair<Date, float> row;
  try {
    row = CSVParser::parseDataRow(line);
  } catch (const CSVParser::RowException& e) {
    std::cout << e.what() << std::endl;
    return;
  }
  std::cout << "first: " << row.first << " | second: " << row.second
            << std::endl;

  float conversionRate = _getRateFromDB(row.first);
  std::cout << "conversionRate: " << conversionRate << std::endl;
}

// NEXT:
float BitcoinExchange::_getRateFromDB(const Date& d)
{
  if (_db.find(d) == _db.end()) {
    return _db.getClosestVal(d);
  }

  return _db.getVal(d);
}
