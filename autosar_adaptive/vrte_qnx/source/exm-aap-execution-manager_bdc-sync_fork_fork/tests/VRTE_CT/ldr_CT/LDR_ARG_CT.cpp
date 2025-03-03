//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      LDR_ARG_CT.cpp
/// @brief     Component test for the Arguments.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>
#include <string>
#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/Mutex.hpp"
#include "ldr/Instance.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/InstancePriv.hpp"
#include "mocks/Mock_ExmFlatCfg.hpp"
#include "cfgldr/FlatBufferParser.hpp" // this is a mock

// clang-format on

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

namespace exm
{

namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<FlatBufferParser> g_mockFlatBufferParser;
} // namespace cfgldr

namespace testing
{

class LDR_ARG_CT : public ::testing::Test
{
public:
    void SetUp() override {}

    void TearDown() override {}

    ldr::Instance instance; //!< Component calls component under test
    FuncGroupId funcGroupId = static_cast<FuncGroupId>(0);
    FuncGroupStateId funcGroupStateId = static_cast<FuncGroupStateId>(1);
};

TEST_F(LDR_ARG_CT, add_argSuccessAndget_arg)
{
    EXPECT_EQ(0, instance.init("'dummyAppInst'", "/dummy/path"));
    const char* path_ptr = instance.get_path();
    std::string path = path_ptr;
    EXPECT_EQ("/dummy/path", path);
}

TEST_F(LDR_ARG_CT, add_argFailwithInvalidPath)
{
    EXPECT_EQ(-1, instance.init("'dummyAppInst'", ""));
}

TEST_F(LDR_ARG_CT, clear_argSuccessAndget_arg)
{
    // add argument before clear
    EXPECT_EQ(0, instance.init("'dummyAppInst'", "/dummy/path"));
    std::string path = instance.get_path();
    EXPECT_EQ("/dummy/path", path);

    instance.ClearStartupConfiguration();
    path = instance.get_path();
    EXPECT_EQ("", path);
}

} // namespace testing
} // namespace exm