/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   InFile.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 09:23:19 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/21 10:42:25 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "InFile.hpp"

#include <exception>

// --------------------------------=[ OCF ]=-------------------------------- //

InFile::InFile()
{}

InFile::InFile(const InFile& other): 
{
  (void)other;
}

InFile& InFile::operator=(const InFile& other)
{
  (void)other;
  return (*this);
}

InFile::~InFile()
{}

// --------------------=[ the only constructor exposed ]=-------------------- //

InFile::InFile(const char *fname): _fname(fname), _file(fname, std::fstream::in)
{}

// ----------------------------=[ other funcs ]=---------------------------- //

// no need to throw exception here
const std::string& InFile::getFname() const
{
  return _fname;
}

std::fstream& InFile::getFile()
{
  return _file;
}

// when EOF is reached this is not not good = not bad.
bool InFile::good() const
{
  return (_file.is_open() && _file.good()) || _file.eof();
}
