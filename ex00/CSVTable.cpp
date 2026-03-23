/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVTable.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:43:11 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/23 12:08:09 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CSVTable.hpp"

#include <iostream>

// --------------------------------=[ OCF ]=-------------------------------- //

CSVTable::CSVTable()
{}

CSVTable::CSVTable(const CSVTable& o): _rows(o._rows), _sep(o._sep)
{}

CSVTable& CSVTable::operator=(const CSVTable& o)
{
  if (this != &o) {
    _rows = o._rows;
    _sep  = o._sep;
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

CSVTable::RowNotFoundException::RowNotFoundException(const std::string& msg):
  std::runtime_error("RowNotFoundException: " + msg)
{}
