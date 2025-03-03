//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "mock_flatcfg.h"

#define private public
#include "core/log_config_flatcfg.cpp"
#undef private

#define xstr(s) str_(s)
#define str_(s) #s

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Mock;
using ::testing::Return;

using namespace ara::core;
using bosch::vrte::log::core::LogConfigFlatcfg;

class LogConfigFlatcfg_UT : public ::testing::Test {
   protected:
    LogConfigFlatcfg_UT() : sbuf{nullptr} {
    }

    ~LogConfigFlatcfg_UT() override = default;

    static void SetUpTestCase() {
        mockFlatCfgPtr = new MockFlatCfg();
    }

    static void TearDownTestCase() {
        delete mockFlatCfgPtr;
    }

    // Called before each test
    void SetUp() override {
        // Save cerr's buffer
        sbuf = std::cerr.rdbuf();

        // Redirect cerr to our stringstream buffer or any other stream
        std::cerr.rdbuf(buffer.rdbuf());

        buffer.clear();
        buffer.str(std::string());
    }

    // called after each test
    void TearDown() override {
        // When done redirect cerr to its old self
        std::cerr.rdbuf(sbuf);
        sbuf = nullptr;

        Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
    }

    std::streambuf* sbuf;
    std::stringstream buffer{};
};

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_LoadFlatBufferFails_WithEmptySWClustersList) {
    // Arrange
    const std::string expected_log = "FlatCfg::getSwClusterList is empty, default configuration is used";

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>())));

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}

TEST_F(LogConfigFlatcfg_UT, LogConfigFlatcfg_LoadFlatBufferFails_WithFlatCfgLoadHasError) {
    // Arrange
    const std::string expected_log = "FlatCfg::load failed, cannot load config, Error: Invalid SWCluster name";

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{"SWCL1", "SWCL2"})));

    EXPECT_CALL(*mockFlatCfgPtr, load(ara::core::String("SWCL1")))
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)));

    // Act
    LogConfigFlatcfg cfg{};

    // Assert
    ASSERT_FALSE(cfg.is_load_success_);
    ASSERT_THAT(buffer.str(), HasSubstr(expected_log));
}
