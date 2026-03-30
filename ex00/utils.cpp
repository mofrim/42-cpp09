/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:40:02 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 16:29:40 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"

#include <iostream>

// @brief remove leading and trailing whitespace chars from string
std::string& strip(std::string& str)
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
  str = std::string(it0, ++it1);
  return str;
}
