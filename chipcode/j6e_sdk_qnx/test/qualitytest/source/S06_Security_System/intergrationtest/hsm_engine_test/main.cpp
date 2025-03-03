#include <gtest/gtest.h>
#include <unistd.h>

int main (int argc, char *argv[]) {
	printf("-----otfcrc_api_test start!\n");
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
