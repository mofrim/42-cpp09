/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_CSVParser.cpp                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 08:56:47 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

#include <iostream>

void CSVParser_test_header0()
{
  print_test_topic("CSVParser", "empty file");
  InFile f("./tests/CSVParser_testfiles/empty");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(OK, "empty file caused exception");
  }
}

void CSVParser_test_header1()
{
  print_test_topic("CSVParser", "file with only newline");
  InFile f("./tests/CSVParser_testfiles/only_newline");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(OK, "only-newline-file caused exception");
  }
}

void CSVParser_test_header2()
{
  print_test_topic("CSVParser", "correct file");
  InFile f("./tests/CSVParser_testfiles/correct");
  assert(f.good());

  try {
    std::map<int, std::string> head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(KO, "correct file caused exception");
    assert(false);
  }
  print_test_result(OK, "correct file caused no exception");
}

void CSVParser_test_header3()
{
  print_test_topic("CSVParser", "correct file with spaces");
  InFile f("./tests/CSVParser_testfiles/correct_space");
  assert(f.good());

  std::map<int, std::string> head;
  try {
    head = CSVParser::parseHeader(f);
  } catch (const std::exception& e) {
    print_test_result(KO, "correct file with space caused exception");
    assert(false);
  }
  std::cout << "strip(head[0]): '" << Utils::strip(head[0]) << "'" << std::endl;
  std::cout << "strip(head[1]): '" << Utils::strip(head[1]) << "'" << std::endl;
  assert(head[0] == "date");
  assert(head[1] == "exchange_rate");
  print_test_result(OK, "correct file with space caused no exception");
}

void CSVParser_test_row0()
{
  print_test_topic("CSVParser::parseRow", "everything fine");

  std::string            r0("1912-12-04,123.5");
  std::pair<Date, float> p0;

  try {
    p0 = CSVParser::parseRow(r0);
  } catch (const CSVParser::RowException& e) {
    return;
  }
  std::cout << "p0.first: " << p0.first << ", p0.second: " << p0.second
            << std::endl;
  print_test_result(OK, "lgtm");
}

void CSVParser_test_row1()
{
  print_test_topic("CSVParser::parseRow", "bad date");

  std::string            r0("1912-13-04,123.5");
  std::pair<Date, float> p0;
  bool                   caught_exception = false;

  try {
    p0 = CSVParser::parseRow(r0);
  } catch (const CSVParser::RowException& e) {
    caught_exception = true;
  }

  std::cout << "p0.first: " << p0.first << ", p0.second: " << p0.second
            << std::endl;
  assert(caught_exception);
  print_test_result(OK, "lgtm");
}

void CSVParser_test_row2()
{
  print_test_topic("CSVParser::parseRow", "bad everything");

  std::string            r0("askdjlasjdlajsdj");
  std::pair<Date, float> p0;
  bool                   caught_exception = false;

  try {
    p0 = CSVParser::parseRow(r0);
  } catch (const CSVParser::RowException& e) {
    caught_exception = true;
  }

  std::cout << "p0.first: " << p0.first << ", p0.second: " << p0.second
            << std::endl;
  assert(caught_exception);
  print_test_result(OK, "lgtm");
}

void CSVParser_test_row3()
{
  print_test_topic("CSVParser::parseRow", "empty row");

  std::string            r0("");
  std::pair<Date, float> p0;
  bool                   caught_exception = false;

  try {
    p0 = CSVParser::parseRow(r0);
  } catch (const CSVParser::RowException& e) {
    caught_exception = true;
  }

  std::cout << "p0.first: " << p0.first << ", p0.second: " << p0.second
            << std::endl;
  assert(caught_exception);
  print_test_result(OK, "lgtm");
}

void CSVParser_test_row4()
{
  print_test_topic("CSVParser::parseRow", "no float");

  std::string            r0("1895-01-24,123123u123129808");
  std::pair<Date, float> p0;
  bool                   caught_exception = false;

  try {
    p0 = CSVParser::parseRow(r0);
  } catch (const CSVParser::RowException& e) {
    caught_exception = true;
    print_test_result(OK, "wrong float caused exeception");
    return;
  }

  std::cout << "p0.first: " << p0.first << ", p0.second: " << p0.second
            << std::endl;
  print_test_result(KO, "wrong float should have caused exception");
  assert(caught_exception);
}

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_CSVParser()
{

  CSVParser_test_header0();
  CSVParser_test_header1();
  CSVParser_test_header2();
  CSVParser_test_header3();
  CSVParser_test_row0();
  CSVParser_test_row1();
  CSVParser_test_row2();
  CSVParser_test_row3();
  CSVParser_test_row4();
  return (0);
}

void test_CSVParser()
{
  int ret = 0;
  print_test_section_header("CSVParser Tests");
  try {
    ret = _test_CSVParser();
  } catch (const std::exception& e) {
    print_test_result(OK,
        "Test \"test_CSVParser\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(KO, "Test \"test_CSVParser\" failed with -1");
    g_GlobalResult = KO;
    return;
  }
  print_test_result(OK, "Test \"test_CSVParser\" succeeded =)");
}
