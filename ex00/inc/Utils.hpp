/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 21:15:20 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/03 21:18:49 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

class Utils {
  private:
    Utils();
    Utils(const Utils& other);
    Utils& operator=(const Utils& other);
    ~Utils();

  public:
    static std::string& strip(std::string& str);
    static void dbgPrint(const std::string& prefix, const std::string& msg);
    static bool isPosFloatStr(const std::string& str);
    static bool isValidValue(const std::string& str);
};
