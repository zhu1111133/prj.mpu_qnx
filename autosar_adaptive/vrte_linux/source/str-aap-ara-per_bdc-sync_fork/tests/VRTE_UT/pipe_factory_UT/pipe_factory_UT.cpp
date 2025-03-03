/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_blk2io.h"
#include "tests/mocks/mock_cblockdriver.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_redundancy.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace std;

#include "pipeline/pipe_factory.cpp"

class pipe_factory_UT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestCase()
    {
        mockCBlockDriverPtr = new MockCBlockDriver();
        mockBlk2IoPtr = new MockBlk2Io();
        mockRedundancy = new MockRedundancy();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestCase()
    {
        delete mockCBlockDriverPtr;
        delete mockRedundancy;
        delete mockBlk2IoPtr;
        delete mockPerElementHelperPtr;
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        Mock::VerifyAndClearExpectations(mockCBlockDriverPtr);
        Mock::VerifyAndClearExpectations(mockRedundancy);
        Mock::VerifyAndClearExpectations(mockBlk2IoPtr);
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get());
        Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
    }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    { }
};

/// @brief call "createKvsPipe" success
TEST_F(pipe_factory_UT, createKvsPipeparseconnectSuccess)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NE(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked)));
}

/// @brief call "createKvsPipe", parseConfig fails
TEST_F(pipe_factory_UT, createKvsPipeparseConfigFails)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked)));
}

/// @brief call "createKvsPipe", connectDriver fails
TEST_F(pipe_factory_UT, createKvsPipeparseconnectDriverFails)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked)));
}

/// @brief call "createFsPipe", parseConfig fails
TEST_F(pipe_factory_UT, createFsPipeparseConfigFails)
{

    EXPECT_CALL(*mockRedundancy, parseConfig(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe("",
                                                  pipeline::ExtnOpenMode::kTruncate | pipeline::ExtnOpenMode::kBinary,
                                                  config::FileStorage(utils::mocked)));
}

/// @brief call "createFsPipe", connectDriver fails
TEST_F(pipe_factory_UT, createFsPipeparseconnectDriverFails)
{
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe("",
                                                  pipeline::ExtnOpenMode::kTruncate | pipeline::ExtnOpenMode::kBinary,
                                                  config::FileStorage(utils::mocked)));
}

/// @brief call "createFsPipe", connect pipe fails
TEST_F(pipe_factory_UT, createFsPipeConnectPipe)
{
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, ioctl(PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, connectPipe(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe("",
                                                  pipeline::ExtnOpenMode::kTruncate | pipeline::ExtnOpenMode::kBinary,
                                                  config::FileStorage(utils::mocked)));
}

/// @brief call "createFsPipe", success
TEST_F(pipe_factory_UT, createFsPipeSuccess)
{
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, ioctl(PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, connectPipe(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NE(nullptr,
              pipeline::PipeFactory::createFsPipe("",
                                                  pipeline::ExtnOpenMode::kTruncate | pipeline::ExtnOpenMode::kBinary,
                                                  config::FileStorage(utils::mocked)));
}

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
