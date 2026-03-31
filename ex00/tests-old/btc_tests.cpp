/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   btc_tests.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:01:32 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 22:39:04 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "btc_tests.hpp"

int main()
{
  print_test_section_header("CSVParser::parseHeader tests");
  {
    CSVParser_test_header0();
    nl();
    CSVParser_test_header1();
    nl();
    CSVParser_test_header2();
    nl();
    CSVParser_test_header3();
  }

  nl();

  print_test_section_header("CSVParser::parseRow tests");
  {
    CSVParser_test_row0();
    nl();
    CSVParser_test_row1();
    nl();
    CSVParser_test_row2();
    nl();
    CSVParser_test_row3();
    nl();
    CSVParser_test_row4();
  }

  nl();

  print_test_section_header("Date tests");
  {
    Date_test0();
    nl();
    Date_test1();
  }

  nl();

  print_test_section_header("CSVTable tests");
  {
    CSVTable_test0();
  }

  return 0;
}
