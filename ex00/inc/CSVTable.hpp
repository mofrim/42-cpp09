/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVTable.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:33:36 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 12:48:05 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// In C++11 there is something called `variadic templates`. With this i could
// have declared a completely general CSVTable class here with an arbitrary
// number of columns which all can be typed freely.

#pragma once

#include "Date.hpp"

#include <map>

class CSVTable {
  private:
    std::map<int, std::string> _header;
    std::map<Date, float>      _rows;
    char                       _sep;

  public:
    CSVTable();
    CSVTable(const CSVTable& other);
    CSVTable& operator=(const CSVTable& other);
    ~CSVTable();

    void                       addRow(const Date& date, const float& val);
    void                       delRow(const Date& date);
    std::pair<Date, float>     getRow(const Date& date);
    std::pair<Date, float>     getRow(const std::string& datestr);
    float                      getVal(const Date& date);
    float                      getVal(const std::string& datestr);
    float                      getClosestVal(const Date& date);
    std::map<int, std::string> getHeader();

    void setHeader(const std::string& col0, const std::string& col1);
    void setHeader(std::map<int, std::string>);

    void                            print();
    std::map<Date, float>::iterator find(const Date& d);
    std::map<Date, float>::iterator end();

    class RowNotFoundException: public std::runtime_error {
      public:
        RowNotFoundException(const std::string& msg);
    };

    class ValNotFoundException: public std::runtime_error {
      public:
        ValNotFoundException(const std::string& msg);
    };
};
