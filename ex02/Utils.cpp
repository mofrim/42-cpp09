/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:40:02 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/09 14:56:15 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Utils.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

#ifndef DEBUG
#define DEBUG 0
#endif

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
  if (str.length() == 0)
    return str;
  std::string::iterator it0 = str.begin();
  while (isspace(*it0))
    it0++;
  std::string::iterator it1 = str.end();

  // annoyingly have to take a step backwards because str.end() is one past the
  // end and migth actually be no ws char.
  --it1;

  while (isspace(*it1))
    --it1;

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
