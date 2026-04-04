/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:27 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 12:29:57 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "CSVTable.hpp"
#include "InFile.hpp"

// FIXME: mark const funcs const
class BitcoinExchange {
  private:
    InFile   _dbFile;
    CSVTable _db;
    bool     _readyToProcessInput;

    void  _printFile(InFile& file);
    bool  _parseDB();
    void  _processLine(const std::string& line);
    float _getRateFromDB(const Date& d);

    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);

  public:
    ~BitcoinExchange();
    BitcoinExchange(InFile& dbFile);
    bool init();
    void printValues() const;
    bool processData(InFile& dataFile);
};
