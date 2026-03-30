/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CSVParser_tests.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 16:02:20 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/23 16:57:40 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "btc_tests.hpp"

void CSVParser_test_header0()
{
  print_test_topic("CSVParser", "empty file");
  InFile f("./tests/CSVParser_tesfiles/empty");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(true, "empty file caused exception");
  }
}

void CSVParser_test_header1()
{
  print_test_topic("CSVParser", "file with only newline");
  InFile f("./tests/CSVParser_tesfiles/only_newline");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(true, "only-newline-file caused exception");
  }
}

void CSVParser_test_header2()
{
  print_test_topic("CSVParser", "correct file");
  InFile f("./tests/CSVParser_tesfiles/correct");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(false, "correct file caused exception");
    assert(false);
  }
  print_test_result(true, "correct file caused no exception");
}

void CSVParser_test_header3()
{
  print_test_topic("CSVParser", "correct file with spaces");
  InFile f("./tests/CSVParser_tesfiles/correct_space");
  assert(f.good());

  std::map<int, std::string> head;
  try {
    head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(false, "correct file with space caused exception");
    assert(false);
  }
  std::cout << "strip(head[0]): '" << strip(head[0]) << "'" << std::endl;
  std::cout << "strip(head[1]): '" << strip(head[1]) << "'" << std::endl;
  assert(head[0] == "date");
  assert(head[1] == "exchange_rate");
  print_test_result(true, "correct file with space caused no exception");
}
