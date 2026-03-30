/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   btc_tests.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 15:58:22 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 17:15:33 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "CSVParser.hpp"
#include "CSVTable.hpp"
#include "Date.hpp"
#include "InFile.hpp"
#include "test_utils.hpp"
#include "utils.hpp"

#include <cassert>
#include <iostream>
#include <map>

// CSVParser
void CSVParser_test_header0();
void CSVParser_test_header1();
void CSVParser_test_header2();
void CSVParser_test_header3();

// Date
void Date_test0();
void Date_test1();

// CSVTable
void CSVTable_test0();
