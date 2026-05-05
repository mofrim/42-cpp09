/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Date.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 11:49:07 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 12:36:05 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Date.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

// initializing the class-global days-per-month array
const uint8_t Date::_daysPerMonthArray[12] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// --------------------------------=[ OCF ]=-------------------------------- //

Date::Date(): _year(0), _month(1), _day(1), _delim('-')
{}

Date::Date(const Date& o):
  _year(o._year), _month(o._month), _day(o._day), _delim(o._delim)

{}

Date& Date::operator=(const Date& o)
{
  if (this != &o) {
    _year  = o._year;
    _month = o._month;
    _day   = o._day;
    _delim = o._delim;
  }
  return (*this);
}

Date::~Date()
{}

// ----------------------------=[ Other Ctors ]=---------------------------- //

Date::Date(const std::string& datestr): _delim('-')
{
  if (!setDateFromStr(datestr, _delim)) {
    _year  = 0;
    _month = 1;
    _day   = 1;
  }
}

Date::Date(const std::string& datestr, const char delim): _delim(delim)
{
  if (!setDateFromStr(datestr, _delim)) {
    _year  = 0;
    _month = 1;
    _day   = 1;
  }
}

// ---------------------------=[ other methods ]=--------------------------- //

// @brief get the date formated as YYYY MM DD string seperated by delimiter
std::string Date::getDateStr() const
{
  std::ostringstream os;

  os << std::setfill('0') << std::setw(4) << _year << _delim << std::setw(2)
     << _month << _delim << std::setw(2) << _day;
  return os.str();
}

// @brief Setter function
bool Date::setDateFromStr(const std::string& dstr, char delim)
{
  if (!validateDateStr(dstr, delim))
    return false;

  std::string        year, month, day;
  std::istringstream iss(dstr);

  std::getline(iss, year, delim);
  std::getline(iss, month, delim);
  std::getline(iss, day, delim);

  _year  = std::atoi(year.c_str());
  _month = std::atoi(month.c_str());
  _day   = std::atoi(day.c_str());
  _delim = delim;

  return true;
}

// @brief Setter function from a datestring. Also checks if datestring is valid.
// @return bool false if datestring was not valid, true otherwise
bool Date::setDateFromStr(const std::string& dstr)
{
  if (!validateDateStr(dstr))
    return false;

  std::string        year, month, day;
  std::istringstream iss(dstr);

  std::getline(iss, year, _delim);
  std::getline(iss, month, _delim);
  std::getline(iss, day, _delim);

  _year  = std::atoi(year.c_str());
  _month = std::atoi(month.c_str());
  _day   = std::atoi(day.c_str());

  return true;
}

Date::DateError::DateError(const std::string& date):
  std::runtime_error("DateError: Invalid date " + date)
{}

// ----------------------=[ date validation methods ]=---------------------- //

// @brief validate a datestr
// @return bool depending on if arg is a valid date string
// @default_arg delim = '-', but can be set to arbitrary non-numerical delim
// @exceptions if delim is numeric DateError will be thrown
bool Date::validateDateStr(const std::string& datestr, char delim)
{
  if (isdigit(delim))
    throw DateError("date delimiter cannot be numeric");

  std::map<std::string, std::string> dateFields;
  dateFields["year"]  = "";
  dateFields["month"] = "";
  dateFields["day"]   = "";

  if (_valiDateSyntax(datestr, delim, dateFields) == false)
    return false;

  if (_valiDateSemantics(dateFields) == false)
    return false;

  return true;
}

// @brief validate the syntax of a given datestr
//
// Using a small state machine here in order to train it for bigger projects.
bool Date::_valiDateSyntax(const std::string& datestr,
    char                                      delim,
    std::map<std::string, std::string>&       dateFields)
{
  int fields = 0;

  _DateParseState             state = DP_START;
  std::string::const_iterator it    = datestr.begin();

  while (it != datestr.end()) {
    if ((state == DP_START || state == DP_DELIM) && isdigit(*it)) {
      ++fields;
      state = DP_TIMEVAL;
    }
    else if (*it == delim && state == DP_TIMEVAL)
      state = DP_DELIM;
    else if (!isdigit(*it) && *it != delim)
      return false;
    else if (!isdigit(*it) && *it == delim && state != DP_TIMEVAL)
      return false;
    ++it;
  }

  if (fields != 3)
    return false;

  std::istringstream iss(datestr);
  std::getline(iss, dateFields["year"], delim);
  std::getline(iss, dateFields["month"], delim);
  std::getline(iss, dateFields["day"], delim);

  if (dateFields["year"].length() != 4 || dateFields["month"].length() != 2 ||
      dateFields["day"].length() != 2)
    return false;
  return true;
}

bool Date::_valiDateSemantics(std::map<std::string, std::string>& dateFields)
{
  uint16_t year  = std::atoi(dateFields["year"].c_str());
  uint16_t month = std::atoi(dateFields["month"].c_str());
  uint16_t day   = std::atoi(dateFields["day"].c_str());

  if (month > 12 || month < 1)
    return false;

  if (month == 2) {
    if (Date::is_leap(year))
      return 1 <= day && day <= 29;
    if (!Date::is_leap(year) && day > 28)
      return false;
  }

  if (day > _daysPerMonthArray[month - 1] || day < 1)
    return false;

  return true;
}

// @brief return true if year is a leap year
bool Date::is_leap(uint16_t year)
{
  return (year % 400 == 0) || (year % 100 != 0 && year % 4 == 0);
}

// need this for being able to use Date as key in std::map
bool Date::operator==(const Date& o) const
{
  if (_year == o._year && _month == o._month && _day == o._day &&
      _delim == o._delim)
    return true;
  return false;
}

bool Date::operator<(const Date& o) const
{
  if (_year > o._year)
    return false;
  if (_year == o._year && _month > o._month)
    return false;
  if (_year == o._year && _month == o._month && _day > o._day)
    return false;

  return true;
}

bool Date::operator<=(const Date& o) const
{
  if (*this < o || *this == o)
    return true;
  return false;
}

// -----------------------=[ out-of-class operator ]=----------------------- //

// printing op for easy output of Dates
std::ostream& operator<<(std::ostream& os, const Date& d)
{
  os << d.getDateStr();
  return os;
}
