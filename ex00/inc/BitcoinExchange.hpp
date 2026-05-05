/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:27 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 12:28:26 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "CSVTable.hpp"
#include "InFile.hpp"

class BitcoinExchange {
  private:
    InFile   _dbFile;
    CSVTable _db;
    bool     _readyToProcessInput;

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
    bool processData(InFile& dataFile);
};
