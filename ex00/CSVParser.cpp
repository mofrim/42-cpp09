/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:33:47 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/21 14:26:55 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CSVParser.hpp"

#include <exception>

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

CSVParser::CSVParser(std::fstream& file)
{
  if (!file.is_open() || !file.bad())
    throw std::runtime_error("CSVParser: could not parse file");
}

// NEXT:
// - parse header and derive delimiter from it (allow only certain non-word
// chars to be delim)
// - parse the file
