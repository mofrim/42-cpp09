/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:32:06 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/19 16:12:27 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <fstream>

class CSVParser {
  private:
  public:
    CSVParser();
    CSVParser(const CSVParser& other);
    CSVParser& operator=(const CSVParser& other);
    ~CSVParser();
    CSVParser(std::fstream& file);
};
