/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_Date.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 08:58:13 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

#include <iostream>
#include <stdexcept>

void Date_test0()
{
  print_test_topic("Date", "ctor");
  Date d("1999-12-31");
  std::cout << "d.getDateStr(): " << d.getDateStr() << std::endl;

  assert(d.getDateStr() == "1999-12-31");
  print_test_result(true, "lgtm");
}

void Date_test1()
{
  print_test_topic("Date", "ctor, wrong dates");

  Date d0("ahskdjhas");
  assert(d0.getDateStr() == "0000-01-01");

  Date d1("2099-13-30");
  assert(d1.getDateStr() == "0000-01-01");

  Date d2("2099-12-32");
  assert(d2.getDateStr() == "0000-01-01");

  Date d3("2099-12--31");
  assert(d3.getDateStr() == "0000-01-01");

  Date d4("2099-02-31");
  assert(d4.getDateStr() == "0000-01-01");

  print_test_result(true, "lgtm");
}

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_Date()
{
  Date_test0();
  nl();
  Date_test1();
  return (0);
}

void test_Date()
{
  int ret = 0;
  print_test_section_header("Date");
  try {
    ret = _test_Date();
  } catch (const std::exception& e) {
    print_test_result(false,
        "Test \"test_Date\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(false, "Test \"test_Date\" failed with -1");
    g_GlobalResult = KO;
    return;
  }
  print_test_section_header("Date");
  print_test_result(true, "all tests in \"test_Date.cpp\" succeeded =)");
}
