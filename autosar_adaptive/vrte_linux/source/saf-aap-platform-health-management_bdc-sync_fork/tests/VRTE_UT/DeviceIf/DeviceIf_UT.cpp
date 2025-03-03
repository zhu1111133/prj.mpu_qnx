//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      DeviceIf_UT.cpp
/// @brief     This unit test case is to verify the DeviceIf implementation.
//=============================================================================
#include <fcntl.h>

#include "bosch/vrte/saf/watchdog/DeviceIf.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using bosch::vrte::saf::watchdog::DeviceIf;
using ::testing::Eq;

namespace tests
{
namespace unittests
{
namespace deviceif_ut
{

namespace fixture
{
class DeviceIf_UT : public ::testing::Test
{
};
}  // namespace fixture

using fixture::DeviceIf_UT;

TEST_F(DeviceIf_UT, open)
{
    const auto result = DeviceIf::open("non/existing/file", O_WRONLY);
    ASSERT_THAT(result, Eq(-1));
}

TEST_F(DeviceIf_UT, close)
{
    const std::int32_t invalidFd = 123;
    const auto result = DeviceIf::close(invalidFd);
    ASSERT_THAT(result, Eq(-1));
}

TEST_F(DeviceIf_UT, write)
{
    const std::int32_t invalidFd = 123;
    const char* buf = "A";
    const auto result = DeviceIf::write(invalidFd, buf, 1);
    ASSERT_THAT(result, Eq(-1));
}

TEST_F(DeviceIf_UT, ioctl)
{
    const std::int32_t invalidFd = 123;
    const std::int32_t invalidRequest = 0;
    const auto result = DeviceIf::ioctl(invalidFd, invalidRequest, nullptr);
    ASSERT_THAT(result, Eq(-1));
}

}  // namespace deviceif_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testresult = RUN_ALL_TESTS();

    return testresult;
}
