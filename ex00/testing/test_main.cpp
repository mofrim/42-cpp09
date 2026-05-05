#include "tests.hpp"
#include "test_utils.hpp"
#include "test_hdr.hpp"
int main()
{
  test_CSVParser();
  nl();
  test_CSVTable();
  nl();
  test_Date();
  nl();
  test_isPosFloatStr();
  nl();
  test_isValidValue();
  nl();
  test_strip();
  nl();
  print_final_result();
  if (g_GlobalResult == OK)
    print_test_result(OK, "All tests passed 8)");
  else
    print_test_result(KO, "At least one test failed :/");
  return 0;
}
