#include "test-utils.hpp"
#include "tests.hpp"
int main()
{
	print_test_file_header("test_example2");
	test_example2();
	print_test_file_header("test_server_init");
	test_server_init();
	print_test_file_header("test_socket");
	test_socket();
}
