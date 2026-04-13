#include "gtest/gtest.h"

namespace
{
constexpr int kMaxArgsNum = 6;

int ValidateMainArgs(int argc, char* argv[])
{
	if (argc > kMaxArgsNum) {
		return 1;
	}
	if ((argc > 1) && (argv == nullptr)) {
		return 1;
	}
	return 0;
}
}  // namespace

TEST(ExePkgManagerTest, ShouldFailWhenArgcGreaterThanMax)
{
	EXPECT_EQ(ValidateMainArgs(7, nullptr), 1);
}

TEST(ExePkgManagerTest, ShouldFailWhenArgvNullAndArgcGreaterThanOne)
{
	EXPECT_EQ(ValidateMainArgs(2, nullptr), 1);
}

TEST(ExePkgManagerTest, ShouldPassForNormalInput)
{
	char arg0[] = "pkg";
	char* argv[] = {arg0, nullptr};
	EXPECT_EQ(ValidateMainArgs(1, argv), 0);
}
