/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 13:01:27 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/20 10:01:36 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "InFile.hpp"

#include <fstream>
#include <map>

// TODO:
// class Date;

class BitcoinExchange {
  private:
    // std::map<Date, int> _db;

    void _printFile(InFile& file);
    // void _parseDB(std::fstream& file);

  public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();
    BitcoinExchange(InFile& dbFile, InFile& dataFile);

    void printValues() const;
};
