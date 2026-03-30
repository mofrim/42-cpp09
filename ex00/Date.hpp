/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Date.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 11:416:37 by fmaurer           #+#    #+# */
/*   Updated: 2026/03/30 17:13:21 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <map>
#include <ostream>
#include <stdexcept>
#include <stdint.h>
#include <string>

// YYYY-MM-DD Date class
class Date {
  private:
    uint16_t _year;
    uint16_t _month;
    uint16_t _day;
    char     _delim;

    static bool _valiDateSyntax(const std::string& datestr,
        char                                       delim,
        std::map<std::string, std::string>&        dateFields);
    static bool _valiDateSemantics(
        std::map<std::string, std::string>& dateFields);

    // choosing to make this class global, as this is IMO the best solution
    static const uint8_t _daysPerMonthArray[12];

    // also making this enum class-private as it will never be used outside of
    // this class
    enum _DateParseState { DP_START, DP_TIMEVAL, DP_DELIM };

  public:
    Date();
    Date(const Date& other);
    Date& operator=(const Date& other);
    ~Date();
    Date(const std::string& datestr);
    Date(const std::string& datestr, const char delim);

    std::string getDateStr() const;
    bool        setDateFromStr(const std::string& dstr, char delim = '-');
    bool        setDateFromStr(const std::string& dstr);

    class DateError: public std::runtime_error {
      public:
        DateError(const std::string& msg);
    };

    // exposing these functions as static members, because they might be
    // universally useful
    static bool validateDateStr(const std::string& datestr, char delim = '-');
    static bool is_leap(uint16_t year);
    static bool is_valid_date(const std::string& year,
        const std::string&                       month,
        const std::string&                       day);

    bool operator==(const Date& o) const;
    bool operator<(const Date& o) const;
    bool operator<=(const Date& o) const;
};

std::ostream& operator<<(std::ostream& os, const Date& d);
