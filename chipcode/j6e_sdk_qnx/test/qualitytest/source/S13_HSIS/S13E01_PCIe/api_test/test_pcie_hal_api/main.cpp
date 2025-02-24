
#include "test_parse.h"
#include "gtest/gtest.h"
#include "common_log.h"

using namespace std;

int main(int argc, char *argv[])
{
	g_number = 1;
	g_topic = 0;

	parse_opts(argc, argv);
	if (argc < 2) {
		print_usage(argv[0]);
		exit(1);
	}

	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}