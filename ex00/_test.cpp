#include "Date.hpp"

#include <iostream>

int main(int ac, char **av)
{
  (void)ac, (void)av;

  Date d("1999-12-31");

  std::cout << "d.getDateStr(): " << d.getDateStr() << std::endl;

  return (0);
}
