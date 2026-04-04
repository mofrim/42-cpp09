#include "tests.hpp"
#include "test_utils.hpp"
#include "test_hdr.hpp"
int main()
{
  print_final_result();
  if (g_GlobalResult == OK)
    print_test_result(OK, "All tests passed 8)");
  else
    print_test_result(KO, "At least one test failed :/");
  return 0;
}
