/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Date_tests.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 16:38:39 by fmaurer           #+#    #+#             */
/*   Updated: 2026/03/30 16:49:08 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Date.hpp"
#include "btc_tests.hpp"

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
