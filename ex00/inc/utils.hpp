/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:52:41 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/01 21:52:06 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include "constants.hpp"

#include <string>

std::string& strip(std::string& str);
bool         isPosFloatStr(const std::string& str);
void         dbgPrint(const std::string& prefix, const std::string& msg);
