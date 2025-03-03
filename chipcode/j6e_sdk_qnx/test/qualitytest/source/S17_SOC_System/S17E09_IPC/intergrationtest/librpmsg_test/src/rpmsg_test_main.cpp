/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "gtest/gtest.h"

int main(int argc, char* argv[]) {
	// init gtest
	::testing::InitGoogleTest(&argc, argv);

	// run test case
	return RUN_ALL_TESTS();
}
