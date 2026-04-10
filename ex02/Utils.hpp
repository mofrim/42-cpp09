/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 21:15:20 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/09 16:01:00 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <sstream>
#include <string>

#ifndef DEBUG
#define DEBUG 0
#endif

class Utils {
  private:
    Utils();
    Utils(const Utils& other);
    Utils& operator=(const Utils& other);
    ~Utils();

  public:
    static std::string& strip(std::string& str);
    static void dbgPrint(const std::string& prefix, const std::string& msg);

    template <typename T>
    static std::string toString(T num)
    {
      std::ostringstream oss;
      oss << num;
      return (oss.str());
    }

    template <typename T>
    static void dbgPrintConti(const T& c)
    {
      if (DEBUG) {
        typename T::const_iterator it = c.begin();
        std::cout << "\e[33m{";
        while (it != c.end()) {
          std::cout << *it << (it + 1 != c.end() ? ", " : "");
          it++;
        }
        std::cout << "}\e[0m" << std::endl;
      }
    }
};
