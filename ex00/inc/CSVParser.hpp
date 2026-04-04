/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:32:06 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 12:13:16 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// CSVParser will be initialized with a InFile and optionally with a delim. From
// that InFile it will read the first line and try to guess the delim if not
// given.
//
// CSVTable db = CSVParser::parse(dbFile);
// if (db.size() == 0)
//    error

#pragma once

#include "Date.hpp"
#include "InFile.hpp"

#include <fstream>
#include <map>

class CSVParser {
  private:
    CSVParser();
    CSVParser(const CSVParser& other);
    CSVParser& operator=(const CSVParser& other);
    ~CSVParser();

  public:
    // @throws HeaderException if something goes wrong
    static std::map<int, std::string> parseHeader(InFile& file, char sep = ',');

    // @throws RowException if something goes wrong
    static std::pair<Date, float> parseRow(
        const std::string& r, char sep = ',');

    // specialised row parsing func for parsing btc input files
    static std::pair<Date, float> parseDataRow(
        const std::string& r, char sep = '|');

    class HeaderException: public std::runtime_error {
      public:
        HeaderException(const std::string& msg);
    };

    class RowException: public std::runtime_error {
      public:
        RowException(const std::string& msg);
    };
};
