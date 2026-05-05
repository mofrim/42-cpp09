/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_strip.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/05/05 12:05:14 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_strip()
{
  print_test_topic("test_strip", "moep");

  std::string s("");
  Utils::strip(s);
  if (!s.empty())
    return -1;

  s = "1";
  Utils::strip(s);
  if (!(s == "1"))
    return -1;

  s = " ";
  Utils::strip(s);
  if (!s.empty())
    return -1;

  s = "\t  ";
  Utils::strip(s);
  if (!s.empty())
    return -1;

  s = "\tab c  ";
  Utils::strip(s);
  if (!(s == "ab c"))
    return -1;

  return (0);
}

void test_strip()
{
  int ret = 0;
  print_test_section_header("strip");
  try {
    ret = _test_strip();
  } catch (const std::exception& e) {
    print_test_result(false,
        "Test \"test_strip\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(false, "Test \"test_strip\" failed with -1");
    g_GlobalResult = KO;
    return;
  }
  print_test_section_header("strip");
  print_test_result(true, "Test \"test_strip\" succeeded =)");
}
