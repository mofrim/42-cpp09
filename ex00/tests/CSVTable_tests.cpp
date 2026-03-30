/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVTable_tests.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 17:15:49 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 17:19:34 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "btc_tests.hpp"

void CSVTable_test0()
{
  CSVTable csv;
  csv.setHeader("miep", "moep");
  csv.addRow(Date("1984-04-19"), 0.7);
  csv.addRow(Date("1981-03-19"), 3.7);
  csv.addRow(Date("1989-05-19"), -0.7);
  csv.addRow(Date("1971-01-19"), 19.7);
  csv.addRow(Date("1984-09-19"), 120.7);
  csv.addRow(Date("1984-11-19"), 7);
  csv.print();
}
