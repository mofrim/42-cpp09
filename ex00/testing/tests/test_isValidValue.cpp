/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test-isValidValue.cpp                                  :+:      :+:    :+:
 */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/01 17:37:58 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_isValidValue()
{
  print_test_topic("test_isValidValue", "");
  int ret = 0;

  std::string fstr("1.0");
  if (!Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is valid");

  fstr = "1000.0";
  if (!Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is valid");

  fstr = "1000.1";
  if (Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is not valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is not valid");

  fstr = "1000.0000000001";
  if (Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is not valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is not valid");

  fstr = "-0.00001";
  if (Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is not valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is not valid");

  fstr = "0.00001";
  if (!Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is valid");

  fstr = "00.00001";
  if (Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is invalid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is invalid");

  fstr = "0.000.01";
  if (Utils::isValidValue(fstr)) {
    print_test_result(KO, fstr + " is invalid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is invalid");

  return ret;
}

void test_isValidValue()
{
  int ret = 0;
  print_test_section_header("Utils::isValidValue");
  try {
    ret = _test_isValidValue();
  } catch (const std::exception& e) {
    print_test_result(false,
        "Test \"test_isValidValue\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(false, "Test \"test_isValidValue\" failed with -1");
    g_GlobalResult = KO;
    return;
  }
  print_test_section_header("Utils::isValidValue");
  print_test_result(true, "Test \"test_isValidValue\" succeeded =)");
}
