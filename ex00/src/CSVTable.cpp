/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVTable.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:43:11 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 12:38:02 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CSVTable.hpp"

#include <iostream>

// --------------------------------=[ OCF ]=-------------------------------- //

CSVTable::CSVTable(): _rows(), _sep(',')
{
  _header[0] = "null";
  _header[1] = "null";
}

CSVTable::CSVTable(const CSVTable& o):
  _header(o._header), _rows(o._rows), _sep(o._sep)
{}

CSVTable& CSVTable::operator=(const CSVTable& o)
{
  if (this != &o) {
    _header = o._header;
    _rows   = o._rows;
    _sep    = o._sep;
  }
  return (*this);
}

CSVTable::~CSVTable()
{}

// ---------------------------=[ other methods ]=--------------------------- //

void CSVTable::addRow(const Date& date, const float& val)
{
  _rows[date] = val;
}

void CSVTable::delRow(const Date& date)
{
  _rows.erase(date);
}

std::pair<Date, float> CSVTable::getRow(const Date& date)
{
  if (_rows.find(date) != _rows.end())
    return std::make_pair(date, _rows[date]);
  throw RowNotFoundException(
      "count not find row with date " + date.getDateStr());
}

std::pair<Date, float> CSVTable::getRow(const std::string& datestr)
{
  Date date(datestr);
  if (_rows.find(date) != _rows.end())
    return std::make_pair(date, _rows[date]);
  throw RowNotFoundException(
      "count not find row with date " + date.getDateStr());
}

float CSVTable::getVal(const Date& date)
{
  if (_rows.find(date) != _rows.end())
    return _rows[date];
  throw RowNotFoundException(
      "count not find row with date " + date.getDateStr());
}

float CSVTable::getVal(const std::string& datestr)
{
  Date date(datestr);
  if (_rows.find(date) != _rows.end())
    return _rows[date];
  throw RowNotFoundException(
      "count not find row with date " + date.getDateStr());
}

// the main algo for finding the closest Date which is older then the given
// date.
float CSVTable::getClosestVal(const Date& date)
{
  std::map<Date, float>::iterator it = _rows.begin();
  if (!(it->first <= date))
    return it->second;
  while (it != _rows.end() && it->first <= date) {
    ++it;
  }
  return (--it)->second;
}

std::map<int, std::string> CSVTable::getHeader()
{
  return _header;
}

void CSVTable::setHeader(const std::string& col0, const std::string& col1)
{
  _header[0] = col0;
  _header[1] = col1;
}

void CSVTable::setHeader(std::map<int, std::string> h)
{
  _header = h;
}

void CSVTable::print()
{
  std::cout << _header[0] << _sep << _header[1] << std::endl;
  std::map<Date, float>::iterator it = _rows.begin();
  while (it != _rows.end()) {
    std::cout << it->first << _sep << it->second << std::endl;
    it++;
  }
}

std::map<Date, float>::iterator CSVTable::find(const Date& d)
{
  return _rows.find(d);
}

std::map<Date, float>::iterator CSVTable::end()
{
  return _rows.end();
}

CSVTable::RowNotFoundException::RowNotFoundException(const std::string& msg):
  std::runtime_error("RowNotFoundException: " + msg)
{}
