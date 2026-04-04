/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_hdr-template.hpp                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 16:00:31 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 09:02:52 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#ifndef OK
#define OK true
#endif

#ifndef KO
#define KO false
#endif

// global result marker
static bool g_GlobalResult = OK;

#include <cassert>
#include <iostream>
#include <map>
#include <stdexcept>
#include "BitcoinExchange.hpp"
#include "constants.hpp"
#include "CSVParser.hpp"
#include "CSVTable.hpp"
#include "Date.hpp"
#include "InFile.hpp"
#include "Utils.hpp"
