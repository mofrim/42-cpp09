/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:40:02 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 14:56:31 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Utils.hpp"
#include "constants.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

// --------------------------------=[ OCF ]=-------------------------------- //

Utils::Utils()
{}

Utils::Utils(const Utils& other)
{
  (void)other;
}

Utils& Utils::operator=(const Utils& other)
{
  (void)other;
  return (*this);
}

Utils::~Utils()
{}

// -----------------------------=[ the utils ]=----------------------------- //

// @brief remove leading and trailing whitespace chars from string
std::string& Utils::strip(std::string& str)
{
  if (str.empty())
    return str;
  std::string::iterator it0 = str.begin();
  while (isspace(*it0) && it0 != str.end())
    ++it0;

  if (it0 == str.end()) {
    str.clear();
    return str;
  }

  std::string::iterator it1 = str.end();

  // take a step backwards because str.end() is one past the end of str
  --it1;

  while (isspace(*it1) && it1 != it0) {
    --it1;
  }

  // yep. and again, the range-ctor is excluding the end. this is not what we
  // want, so we need to increment.
  //
  // NOTE: this can fail with std::length_error exception when the string, we
  // are trying to create here is longer than std::string::max_size(). this is
  // why we wrap it.

  try {
    str = std::string(it0, ++it1);
  } catch (const std::length_error& e) {
    std::cout << "std::length_error: " << e.what() << std::endl;
  }
  return str;
}

void Utils::dbgPrint(const std::string& prefix, const std::string& msg)
{
  if (DEBUG)
    std::cout << "\e[33m[DBG <" << prefix << ">] " << msg << "\e[0m\n";
}

// Mini-Roadmap:
//
//  1. write isPosFloatStr which detects a general positive float string
//  2. use that func in `isValidInputVal` or something like that limiting the
//  float strin to 0 <= x <= 1000
bool Utils::isPosFloatStr(const std::string& str)
{
  bool dp = false;

  if (str.length() == 0)
    return false;

  if (!isdigit(str[0]))
    return false;

  // only numbers like 0.[digits] are valid. not something like 0123.[digits] or
  // 000000123.
  if (str[0] == '0' && str.length() != 1 &&
      (str.find('.') == std::string::npos ||
          (str.length() > 2 && str[1] != '.')))
  {
    dbgPrint("isPosFloatStr", "started with 0 but no dp followed: " + str);
    return false;
  }

  for (std::string::const_iterator it = str.begin(); it != str.end(); it++) {
    if (!isdigit(*it) && (dp || *it != '.')) {
      dbgPrint("isPosFloatStr",
          "more than one decimal point or other non-digit char: " + str);
      return false;
    }
    if (*it == '.')
      dp = true;
  }

  double d = strtod(str.c_str(), NULL);
  if (((d == HUGE_VAL || d == -HUGE_VAL) && errno == ERANGE) ||
      d > std::numeric_limits<float>::max() || d < 0)
  {
    dbgPrint("isPosFloatStr", "number to large or negative: " + str);
    return false;
  }

  return true;
}

// checks if a given value is a valid float str 0 < val < 1000
bool Utils::isValidValue(const std::string& str)
{
  if (!isPosFloatStr(str))
    return false;
  double d = strtod(str.c_str(), NULL);
  if (1000 < d || d < 0)
    return false;
  return true;
}
