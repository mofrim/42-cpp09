/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_template.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/01 15:52:36 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "proj_hdrs.hpp"
#include "test_utils.hpp"

#include <iostream>
#include <stdexcept>

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_template()
{
  print_test_topic("test_template", "moep");
  return (0);
}

void test_template()
{
  int ret = 0;
  print_test_section_header("template test section header");
  try {
    ret = _test_template();
  } catch (const std::exception& e) {
    print_test_result(false,
        "Test \"test_template\" failed with following exception:\n" +
            std::string(e.what()));
  }
  if (ret == -1) {
    print_test_result(false, "Test \"test_template\" failed with -1");
  }
  print_test_result(false, "Test \"test_template\" succeeded =)");
}
