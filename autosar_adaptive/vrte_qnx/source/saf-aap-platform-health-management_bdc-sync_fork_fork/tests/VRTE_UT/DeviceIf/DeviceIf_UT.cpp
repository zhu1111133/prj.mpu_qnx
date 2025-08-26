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
#include "posix/MockSysIoctl.h"

using bosch::vrte::saf::watchdog::DeviceIf;
using ::testing::Eq;

namespace tests
{
namespace unittests
{
namespace deviceif_ut
{

// clang-format off
/// @brief Unit Test of class DeviceIf
///
/// @page DeviceIfUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DeviceIf_UT
///     :id: TS_UT_WATCHDOG-DEVICEIF
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_WATCHDOG
///     :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface
///
///     **Test Scope**
///
///         Verify the functional behavior of DeviceIf on a class level.
///
///     **Test Design**
///
///         Google test with actual usage of os interfaces for open(), close() and write().
///         Mocked interface for ioctl().
///         For testing a default file is created with:
///
///            - filepath = "default_file" (s_defaultFilepath)
///            - file descriptor = s_defaultFd
///
///      **Test Method Rationales**
///
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///        | Method            | Test Method     | Details                           | Test case reference                   |
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///        | open()            | Equivalence,    | | - success                       | |                                     |
///        |                   | Interface       | |   - Creating file (only QNX)    | | `VerifyOpen`_                       |
///        |                   |                 | |   - Opening file                | | `VerifyOpen`_                       |
///        |                   |                 | | - failure                       | |                                     |
///        |                   |                 | |   - Opening file                | | `VerifyOpen`_                       |
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///        | close()           | Equivalence,    | | - success                       | | `closeValidFd`_                     |
///        |                   | Interface       | | - failure                       | |                                     |
///        |                   |                 | |   - Invalid file descriptor     | | `closeInvalidFd`_                   |
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///        | write()           | Equivalence,    | | - success                       | |                                     |
///        |                   | Interface       | |   - write nothing               | | `VerifyValidWrite`_                 |
///        |                   |                 | |   - write one char              | | `VerifyValidWrite`_                 |
///        |                   |                 | |   - write > one char (125)      | | `VerifyValidWrite`_                 |
///        |                   |                 | |   - write max is not testable   | | SSIZE_MAX is e.g. LONG_MAX for QNX, |
///        |                   |                 | |                                 | | which is several 1000 petabytes     | 
///        |                   |                 | | - failure                       | |                                     |
///        |                   |                 | |   - file read only              | | `VerifyWriteReadOnly`_              |
///        |                   |                 | |   - invalid file descriptor     | | `VerifyWriteInvalidFd`_             |
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///        | ioctl()           | Boundary,       | | - Forwarding to ioctl()         | |                                     |
///        |                   | Interface       | |   - Min values                  | | `VerifyIoctl`_                      |
///        |                   |                 | |   - Mid values                  | | `VerifyIoctl`_                      |
///        |                   |                 | |   - Max values                  | | `VerifyIoctl`_                      |
///        |                   |                 | | - Returning from ioctl()        | | `VerifyIoctl`_                      |
///        +-------------------+-----------------+-----------------------------------+---------------------------------------+
///
///      .. note::
///         As there are no dedicated requirements for this class, requirements based testing method is not
///         applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: DeviceIfUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

namespace fixture
{

static const char* s_defaultFilepath{"default_file"};
static int32_t s_defaultFd{-1};

class DeviceIf_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        s_defaultFd = ::open(s_defaultFilepath, O_CREAT | O_RDWR, S_IRWXU);
        ASSERT_GE(s_defaultFd, 0);
    }

    void TearDown() override
    {
        (void)close(s_defaultFd);
        ASSERT_EQ(remove(s_defaultFilepath), 0);
    }
};
}  // namespace fixture

using fixture::DeviceIf_UT;

class DeviceIf_UT_paramOpen : public ::testing::WithParamInterface<std::tuple<std::string, int32_t, bool, std::string>>,
                              public DeviceIf_UT
{
};

TEST_P(DeviceIf_UT_paramOpen, VerifyOpen)
{
    std::string filepath{std::get<0>(GetParam())};
    int32_t flags{std::get<1>(GetParam())};
    const auto result = DeviceIf::open(filepath.c_str(), flags);

    bool success = std::get<2>(GetParam());
    if (success)
    {
        ASSERT_GE(result, 0);
    }
    else
    {
        ASSERT_EQ(result, -1);
    }

    if (flags & O_CREAT)
    {
        ASSERT_EQ(remove(filepath.c_str()), 0);
    }
}

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for open()**
///
/// _`VerifyOpen`
///
/// ========= ==================================================== ============================================
/// Test Step         Description                                               Expected Result
/// ========= ==================================================== ============================================
/// RUN 0     | Call open() wrapper with:                          | Return value: -1
///           |  - filepath = "non/existing/file"                  | (file does not exist)
///           |  - flags = O_WRONLY                                |
/// RUN 1     | Call open() wrapper with:                          | Return value: >0
///           |  - filepath = "some_file"                          | (file is created) (QNX only)
///           |  - flags = O_CREAT                                 | (create file capabilities is not required)
/// RUN 2     | Call open() wrapper with:                          | Return value: >0
///           |  - filepath = <default file path>                  | (file is opened, created in test setup)
///           |  - flags = O_WRONLY                                |
/// ========= ==================================================== ============================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyOpen, DeviceIf_UT_paramOpen,
                         testing::Values(std::make_tuple("non/existing/file", O_WRONLY, false, "fail_to_open_file"),
#ifdef __QNXNTO__
                                         std::make_tuple("some_file", O_CREAT, true, "success_create_file"),
#endif
                                         std::make_tuple(fixture::s_defaultFilepath, O_WRONLY, true,
                                                         "success_open_file")),
                         [](const ::testing::TestParamInfo<DeviceIf_UT_paramOpen::ParamType>& info)
                         {
                             std::string name{std::get<3>(info.param)};
                             return name;
                         });

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for close() - invalid file descriptor**
///
/// _`closeInvalidFd`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Call close() wrapper with:                                  | Return value: -1
///           |  - file descriptor: invalid                                 | (close fails)
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
TEST_F(DeviceIf_UT, closeInvalidFd)
{
    const std::int32_t invalidFd = 123;
    const auto result = DeviceIf::close(invalidFd);
    ASSERT_THAT(result, Eq(-1));
}

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for close() - valid file descriptor**
///
/// _`closeValidFd`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Call close() wrapper with:                                  | Return value: 0
///           |  - file descriptor: s_defaultFd                             | (close success)
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
TEST_F(DeviceIf_UT, closeValidFd)
{
    const auto result = DeviceIf::close(fixture::s_defaultFd);
    ASSERT_THAT(result, Eq(0));
}

class DeviceIf_UT_paramWrite : public ::testing::WithParamInterface<std::string>, public DeviceIf_UT
{
};

TEST_P(DeviceIf_UT_paramWrite, write)
{
    const std::string& input{GetParam()};
    const auto result = DeviceIf::write(fixture::s_defaultFd, input.c_str(), input.size());
    ASSERT_THAT(result, Eq(input.size()));
}

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for close() - valid file descriptor**
///
/// _`VerifyValidWrite`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// RUN 0     | Call write() wrapper with:                                  | Forwarding write request should succeed
///           |  - file descriptor: s_defaultFd                             | Return value: 0
///           |  - buf: "", count 0                                         |
/// RUN 1     | Call write() wrapper with:                                  | Forwarding write request should succeed
///           |  - file descriptor: s_defaultFd                             | Return value: 1
///           |  - buf: "A", count 1                                        |
/// RUN 2     | Call write() wrapper with:                                  | Forwarding write request should succeed
///           |  - file descriptor: s_defaultFd                             | Return value: 125
///           |  - buf: "Successful_write_with_125_characters..........."   | (125 characters)
///           |  - count: 125                                               |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(VerifyValidWrite, DeviceIf_UT_paramWrite,
                         testing::Values("", "A",
                                         "Successful_write_with_125_characters_!\"#$%&'()*+,-.-/"
                                         "0123456789:;<=>=@ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz___"),
                         [](const ::testing::TestParamInfo<DeviceIf_UT_paramWrite::ParamType>& info)
                         {
                             std::string name{"case__" + info.param};
                             return name.substr(0, 42);
                         });

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for write() - invalid file descriptor**
///
/// _`VerifyWriteInvalidFd`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Call write() wrapper with:                                  | Return value: -1
///           |  - file descriptor: invalid                                 | (write fails)
///           |  - buf: "some_input"                                        |
///           |  - count: 10                                                |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
TEST_F(DeviceIf_UT, VerifyWriteInvalidFd)
{
    const std::int32_t invalidFd = 123;
    const std::string input{"some_input"};
    const auto result = DeviceIf::write(invalidFd, input.c_str(), input.size());
    ASSERT_THAT(result, Eq(-1));
}

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for write() - read only file descriptor**
///
/// _`VerifyWriteReadOnly`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// Step 1    | Call open() wrapper with:                                   | Return value: >0
///           |  - filepath = <default file path>                           | (file is opened, created in test setup)
///           |  - flags = O_RDONLY                                         |
/// Step 2    | Call write() wrapper with:                                  | Return value: -1
///           |  - file descriptor: s_defaultFd                             | (write fails)
///           |  - buf: "some_input"                                        |
///           |  - count: 10                                                |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}
TEST_F(DeviceIf_UT, VerifyWriteReadOnly)
{
    int32_t fd{DeviceIf::open(fixture::s_defaultFilepath, O_RDONLY)};
    ASSERT_GE(fd, 0);
    const std::string input{"some_input"};
    const auto result = DeviceIf::write(fd, input.c_str(), input.size());
    ASSERT_THAT(result, Eq(-1));
}

class DeviceIf_UT_paramIoctrl : public ::testing::WithParamInterface<
                                    std::tuple<int32_t, DeviceIf::IoctlRequestType, int32_t*, int32_t, std::string>>,
                                public DeviceIf_UT
{
};

TEST_P(DeviceIf_UT_paramIoctrl, VerifyIoctl)
{
    static_assert(sizeof(int32_t*) == 8);

    int32_t fd{std::get<0>(GetParam())};
    DeviceIf::IoctlRequestType request{std::get<1>(GetParam())};
    int32_t* payload{std::get<2>(GetParam())};
    int32_t expectedReturnValue{std::get<3>(GetParam())};

    s_mockIoctlReturnValue = expectedReturnValue;
    const auto result = DeviceIf::ioctl(fd, request, payload);
    EXPECT_EQ(s_mockIoctlfd, fd);
    EXPECT_EQ(s_mockIoctlRequest, request);
    EXPECT_EQ(s_mockIoctlPayload, payload);
    ASSERT_THAT(result, Eq(s_mockIoctlReturnValue));
}

/// @page DeviceIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify wrapper for ioctl()**
///
/// _`VerifyIoctl`
///
/// ========= ============================================================= ==========================================
/// Test Step         Description                                                        Expected Result
/// ========= ============================================================= ==========================================
/// RUN 0     | Call ioctl() wrapper with:                                  | Expect forwarding of values to ioctl()
///           |  - file descriptor: INT32_MIN                               | Expect return value from ioctl()
///           |  - request: 0 (QNX & Linux)                                 |
///           |  - payload: 0 (address)                                     |
///           | Mock return value: INT32_MIN                                |
/// RUN 1     | Call ioctl() wrapper with:                                  | Expect forwarding of values to ioctl()
///           |  - file descriptor: 42                                      | Expect return value from ioctl()
///           |  - request: 500                                             |
///           |  - payload: 5000 (address)                                  |
///           | Mock return value: 0                                        |
/// RUN 2     | Call ioctl() wrapper with:                                  | Expect forwarding of values to ioctl()
///           |  - file descriptor: INT32_MAX                               | Expect return value from ioctl()
///           |  - request: INT32_MAX (QNX) UINT64_MAX (Linux)              |
///           |  - payload: UINT64_MAX (address)                            |
///           | Mock return value: INT32_MAX                                |
/// ========= ============================================================= ==========================================
///
/// @endverbatim
/// @}

#ifdef __QNXNTO__
constexpr DeviceIf::IoctlRequestType REQUEST_MAX = INT32_MAX;
#else
constexpr DeviceIf::IoctlRequestType REQUEST_MAX = UINT64_MAX;
#endif

INSTANTIATE_TEST_SUITE_P(VerifyIoctl, DeviceIf_UT_paramIoctrl,
                         testing::Values(std::make_tuple(INT32_MIN, 0, (int32_t*)0, INT32_MIN, "min_values"),
                                         std::make_tuple(42, 500, (int32_t*)(5000), 0, "mid_values"),
                                         std::make_tuple(INT32_MAX, REQUEST_MAX, (int32_t*)(UINT64_MAX), INT32_MAX,
                                                         "max_values")),
                         [](const ::testing::TestParamInfo<DeviceIf_UT_paramIoctrl::ParamType>& info)
                         {
                             std::string name{std::get<4>(info.param)};
                             return name;
                         });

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
