/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:33:47 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 12:24:04 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CSVParser.hpp"
#include "Utils.hpp"

#include <cstdlib>
#include <iostream>

// --------------------------------=[ OCF ]=-------------------------------- //

CSVParser::CSVParser()
{}

CSVParser::CSVParser(const CSVParser& other)
{
  (void)other;
}

CSVParser& CSVParser::operator=(const CSVParser& other)
{
  (void)other;
  return (*this);
}

CSVParser::~CSVParser()
{}

// ------------------------------=[ OCF end ]=------------------------------ //

std::map<int, std::string> CSVParser::parseHeader(InFile& file, char sep)
{
  std::string head;
  if (std::getline(file.getFile(), head).bad())
    throw HeaderException("failed getting header");

  int i = 0;
  for (std::string::iterator it = head.begin(); it != head.end(); it++)
    if (*it == sep)
      i++;
  if (i != 1)
    throw HeaderException(
        "exactly 2 columns devided by 1 separator required in header");
  std::map<int, std::string> header;
  file.getFile().seekg(0);
  if (std::getline(file.getFile(), header[0], sep).bad())
    throw HeaderException("failed getting header");
  if (std::getline(file.getFile(), header[1]).bad())
    throw HeaderException("failed getting header");

  Utils::strip(header[0]);
  Utils::strip(header[1]);
  return header;
}

// so.... atm, this would be the correct parsing function for the db-file bc it
// uses isPosFloatStr(). for the input-files we would need to use
// isValidValue() for checking correctness of values.
std::pair<Date, float> CSVParser::parseRow(const std::string& r, char sep)
{
  int                         i = 0;
  std::string::const_iterator sep_pos;

  for (std::string::const_iterator it = r.begin(); it != r.end(); it++)
    if (*it == sep) {
      i++;
      sep_pos = it;
    }
  if (i != 1)
    throw RowException("bad input => " + r);

  std::string datestr(r.begin(), sep_pos);
  Utils::strip(datestr);
  if (!Date::validateDateStr(datestr))
    throw RowException("invalid date => " + datestr);

  std::string floatstr = std::string(sep_pos + 1, r.end()).c_str();
  Utils::strip(floatstr);
  if (!Utils::isPosFloatStr(floatstr)) {
    Utils::dbgPrint("parseRow", floatstr + " isn't pos float str");
    if (strtod(floatstr.c_str(), NULL) < 0)
      throw RowException("not a positive number");
    throw RowException("invalid value in row '" + r + "'");
  }

  return std::pair<Date, float>(Date(datestr), atof(floatstr.c_str()));
}

// this one finally is for parsing rows from the input data files. a bit more
// specialised than parseRow.
std::pair<Date, float> CSVParser::parseDataRow(const std::string& r, char sep)
{
  std::pair<Date, float> row;

  try {
    row = parseRow(r, sep);
  } catch (const RowException& e) {
    throw;
  }

  if (0 > row.second || row.second > 1000.0)
    throw RowException("too large a number");

  return row;
}

CSVParser::HeaderException::HeaderException(const std::string& msg):
  std::runtime_error("Error: " + msg)
{}

CSVParser::RowException::RowException(const std::string& msg):
  std::runtime_error("Error: " + msg)
{}
