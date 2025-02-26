//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      T_FLATBUFFER_PARSER_UT.cpp
/// @brief     Unit tests for the Flatbuffer Parser class
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================

#define private public
#include "cfgldr/FlatBufferParser.hpp"
#undef private

#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"

#include "TestMacros.hpp"
#include "mocks/Mock_FlatbufferParser.hpp"

#include "gtest/gtest.h"

namespace exm
{

namespace testing
{

/// @class    FlatBufferParser_UT
/// @brief Fixture for Functional Group Manager GetState component testing
///
/// @page FlatBufferParser_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FlatBufferParser_UT
///      :id: TS_UT_FlatBufferParser
///      :status: accepted
///      :tests:
///         SC_EXM_FGM
///
///      **Test Scope**
///
///          This test is focusing on Function Group Manager GetState functionality.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FGM_GetState_UT and FuncGroupManager_SetState class.
///
///      **Test cases**
///
///      .. doxygenpage:: FlatBufferParser_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FlatBufferParser_UT : public ::testing::Test{
    public:
        FlatBufferParser_UT();

        virtual ~FlatBufferParser_UT();

        virtual void SetUp();

        virtual void TearDown();
    protected:
        ::exm::cfgldr::FlatBufferParser flatbufferparser;
};

FlatBufferParser_UT::FlatBufferParser_UT() {
}

FlatBufferParser_UT::~FlatBufferParser_UT() {}

void FlatBufferParser_UT::SetUp()
{
    char cwd_buffer[1024];
    getcwd(cwd_buffer, sizeof(cwd_buffer));
    std::string cwd(cwd_buffer);
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd.c_str(), 1);

}

void FlatBufferParser_UT::TearDown()
{
     unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the env variable has been set accordingly by default**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, EnvironmentDefaultSet)
{
    ASSERT_NE(getenv("ECUCFG_ENV_VAR_ROOTFOLDER"), nullptr);
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assert that the construction of the parser didn't fail**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, SimpleInitPass)
{
    ASSERT_EQ(flatbufferparser.isOperational(), StdReturnType::OK);
    ASSERT_EQ(flatbufferparser.loadedCluster, 0);
    ASSERT_EQ(flatbufferparser.swClusters.size(), 2);
    ASSERT_NE(flatbufferparser.rootNode, nullptr);

    ASSERT_EQ(flatbufferparser.clusterMap["Process_1_A"], 0);
    ASSERT_NE(flatbufferparser.processMap["Process_1_A"], nullptr);
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assert that the parser is not operational with no root node**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, notOperationalWithoutClusters)
{
    // Forcibly change root node to NULL
    flatbufferparser.rootNode = nullptr;

    ASSERT_NE(flatbufferparser.isOperational(), StdReturnType::OK);
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that calling reloadConfiguration returns OK**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, reloadConfigurationWorks)
{
    ::testing::NiceMock<Mock_FlatBufferParser> mockParser;

    EXPECT_CALL(mockParser, reloadConfiguration())
        .WillOnce(::testing::Invoke(&mockParser, &Mock_FlatBufferParser::reloadConfiguration_real));

    ASSERT_OK(mockParser.reloadConfiguration());
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the getProcessShortNames returns the correct size**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getShortNamesWorks)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortNames names;
    ASSERT_NE (flatbufferparser.rootNode,nullptr);
    ASSERT_NE (flatbufferparser.rootNode->Process(), nullptr);
    ASSERT_EQ(flatbufferparser.rootNode->Process()->size(), 2);
    ASSERT_OK(flatbufferparser.getProcessShortNames(names));

    ASSERT_EQ(names.size(), 4);
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that getProcessNode works for defined nodes and fails for unknown nodes**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessNodeWorks)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;

    ASSERT_OK(name.TrySetNonEmptyStr("Process_1_A"));

    const EXMFlatBuffer::Process* node = flatbufferparser.getProcessNode(name);
    ASSERT_NE(node, nullptr);
    ASSERT_STREQ(node->shortName()->c_str(), "Process_1_A");

    ASSERT_OK(name.TrySetNonEmptyStr("Process5"));
    node = flatbufferparser.getProcessNode(name);
    ASSERT_EQ(node ,nullptr);

    ASSERT_OK(name.TrySetNonEmptyStr("Process_2"));
    node = flatbufferparser.getProcessNode(name);
    ASSERT_NE(node, nullptr);

    ASSERT_EQ(flatbufferparser.loadedCluster, 1);
    ASSERT_STREQ(node->shortName()->c_str(), "Process_2");
}

}

}