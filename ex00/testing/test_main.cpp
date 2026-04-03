#include "tests.hpp"
#include "test_utils.hpp"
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
}
