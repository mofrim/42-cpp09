/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:40:02 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 10:42:12 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Utils.hpp"

#include <iostream>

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

void Utils::dbgPrint(const std::string& prefix, const std::string& msg)
{
  if (DEBUG)
    std::cout << "\e[33m[DBG <" << prefix << ">] " << msg << "\e[0m\n";
}
