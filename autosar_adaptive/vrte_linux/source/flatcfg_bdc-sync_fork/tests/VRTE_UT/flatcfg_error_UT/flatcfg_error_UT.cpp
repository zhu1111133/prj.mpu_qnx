/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "flatcfg/flatcfg_error.h"

using namespace std;
using namespace ara::core;

using flatcfg::FlatCfgErrorCode;
using flatcfg::global::g_flatcfgErrorDomain;

///
/// UT class to test flatcfg_error-class/file
class flatcfg_error_UT : public testing::Test
{
public:
    void SetUp() override {}
    void TearDown() override {}
};

///
/// Check that "Name" method returns correct string
TEST_F(flatcfg_error_UT, correct_name) { EXPECT_EQ(0, strcmp("FlatCfg", g_flatcfgErrorDomain.Name())); }

///
/// Check that "Message" returns the correct texts for the error codes
TEST_F(flatcfg_error_UT, correct_message)
{
    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kNotInitialized)),
                 "FlatCfg was not initialized before another function was called");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kGeneric)),
                 "Generic internal error");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kParameter)),
                 "Parameter error");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kInvalidConfigPath)),
                 "Root path to the configuration files is invalid");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kInvalidFileName)),
                 "Found filename that is not conform to the rules");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kConfigFiles)),
                 "Handling the config files resulted in an error");

    EXPECT_STREQ(
        g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kMultipleProcessesInPath)),
        "Configuration folder contains configurations for more than one process");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kUnknown)),
                 "An unknown error occurred");

    EXPECT_STREQ(
        g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kMultipleProcessesInPath)),
        "Configuration folder contains configurations for more than one process");

    EXPECT_STREQ(
        g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kMemoryAllocationFailed)),
        "Failed to allocate memory");

    EXPECT_STREQ(
        g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kMemoryAlreadyAllocated)),
        "Memory is already allocated");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kInvalidSWCLName)),
                 "Invalid SWCluster name");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kFileNotFound)),
                 "File not found");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kFileEmpty)),
                 "File is empty");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kFileAccessError)),
                 "File access error");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kInvalidBinaryFormat)),
                 "Invalid binary format");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kBadName)),
                 "Unexpected function cluster name");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kBadVersionMajor)),
                 "Unexpected major version");

    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(FlatCfgErrorCode::kBadVersionMinor)),
                 "Unexpected minor version");

    // Illegal ID
    EXPECT_STREQ(g_flatcfgErrorDomain.Message(static_cast<ErrorDomain::CodeType>(4096)), "An unknown error occurred");
}

///
/// Check that "ThrowAsException" does not throw any exception
TEST_F(flatcfg_error_UT, ThrowAsException)
{
    auto errorcode = flatcfg::MakeErrorCode(FlatCfgErrorCode::kUnknown, ErrorDomain::SupportDataType());
    EXPECT_NO_THROW(g_flatcfgErrorDomain.ThrowAsException(errorcode));
}

///
/// Check return value of "GetFlatCfgDomain" inline function
TEST_F(flatcfg_error_UT, GetFlatCfgDomain) { EXPECT_EQ(&g_flatcfgErrorDomain, &(flatcfg::GetFlatCfgDomain())); }

///
/// Call "MakeErrorCode" inline function
TEST_F(flatcfg_error_UT, MakeErrorCode)
{
    EXPECT_NO_THROW(flatcfg::MakeErrorCode(FlatCfgErrorCode::kUnknown, ErrorDomain::SupportDataType()));
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
