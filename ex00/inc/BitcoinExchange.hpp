/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:27 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 10:56:16 by fmaurer          ###   ########.fr       */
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

    void _printFile(InFile& file);
    bool _parseDB();

    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);

  public:
    ~BitcoinExchange();
    BitcoinExchange(InFile& dbFile);

    int  init();
    void printValues() const;
    int  processData(InFile& dataFile);
};
