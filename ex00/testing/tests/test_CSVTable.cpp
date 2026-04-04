/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_CSVTable.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fmaurer <fmaurer42@posteo.de>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:06:35 by fmaurer           #+#    #+#             */
/*   Updated: 2026/04/04 08:58:07 by fmaurer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_hdr.hpp"
#include "test_utils.hpp"

#include <iostream>
#include <stdexcept>

// test logic goes here, for any failure return (-1) or throw exception.
// otherwise -> success
int _test_CSVTable()
{
  print_test_topic("test_CSVTable", "moep");
  return (0);
}

void test_CSVTable()
{
  int ret = 0;
  print_test_section_header("CSVTable test section header");
  try {
    ret = _test_CSVTable();
  } catch (const std::exception& e) {
    print_test_result(KO,
        "Test \"test_CSVTable\" failed with following exception:\n" +
            std::string(e.what()));
    g_GlobalResult = KO;
    return;
  }
  if (ret == -1) {
    print_test_result(KO, "Test \"test_CSVTable\" failed with -1");
    g_GlobalResult = KO;
    return;
  }
  print_test_result(OK, "Test \"test_CSVTable\" succeeded =)");
}
