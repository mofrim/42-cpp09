/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:33:47 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 10:25:52 by fmaurer          ###   ########.fr       */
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

// TODO: implement _verifyHeader which scans the header for the seperator and
// complains if it finds more than one sep.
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
    throw RowException(
        "exactly 2 columns devided by 1 separator required in row '" + r + "'");

  std::string datestr(r.begin(), sep_pos);
  if (!Date::validateDateStr(datestr))
    throw RowException("invalid date in row '" + r + "'");

  std::string floatstr = std::string(sep_pos + 1, r.end()).c_str();
  if (!Utils::isPosFloatStr(floatstr)) {
    Utils::dbgPrint("parseRow", floatstr + " isn't pos float str");
    throw RowException("invalid value in row '" + r + "'");
  }

  return std::pair<Date, float>(Date(datestr), atof(floatstr.c_str()));
}

CSVParser::HeaderException::HeaderException(const std::string& msg):
  std::runtime_error("CSVParser::HeaderException: " + msg)
{}

CSVParser::RowException::RowException(const std::string& msg):
  std::runtime_error("CSVParser::RowException: " + msg)
{}
