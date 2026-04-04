/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_isPosFloatStr.cpp                                  :+:      :+: :+:
 */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/01 17:03:14 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

#include <limits>

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_isPosFloatStr()
{
  print_test_topic("test_isPosFloatStr", "moep");
  int ret = 0;

  std::string fstr("1.0");
  if (!Utils::isPosFloatStr(fstr)) {
    std::cout << "fstr = " << fstr << " failed" << std::endl;
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " indeed is a valid floatstr");

  fstr = "asdfsd";
  if (Utils::isPosFloatStr(fstr)) {
    std::cout << "fstr = " << fstr << " failed. shouldn't be valid float!"
              << std::endl;
    ret = -1;
  }

  fstr =
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979"
      "123781293712937912739127391721287391287389712389172938712937912739712937"
      "12897389127398172937129371927391273917238971238979";
  if (Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is too large a float");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is no valid float");

  fstr = "00000012";
  if (Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is not valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " indeed is invalid");

  fstr = "15.123712897312737127391279739128739712937912";
  if (!Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " indeed is valid");

  fstr = "-15.123712897312737127391279739128739712937912";
  if (Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is not positive");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is not positive");

  fstr = "1000.0001";
  if (!Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is indeed a valid float str");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is okay!");

  fstr = "-1";
  if (Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is negative");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is okay!");

  fstr = "42";
  if (!Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is integer but valid");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is okay!");

  fstr = "";
  if (Utils::isPosFloatStr(fstr)) {
    print_test_result(KO, fstr + " is empty string");
    ret = -1;
  }
  else
    print_test_result(OK, fstr + " is okay!");

  return ret;
}

void test_isPosFloatStr()
{
  int ret = 0;
  print_test_section_header("Utils::isPosFloatStr");
  try {
    ret = _test_isPosFloatStr();
  } catch (const std::exception& e) {
    print_test_result(KO,
        "Test \"test_isPosFloatStr\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(KO, "Test \"test_isPosFloatStr\" failed :(");
    g_GlobalResult = KO;
    return;
  }
  print_test_section_header("Utils::isPosFloatStr");
  print_test_result(OK, "Test \"test_isPosFloatStr\" succeeded =)");
}
