/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/pipeline/mock_blk2io.h"
#include "tests/mocks/pipeline/mock_cblockdriver.h"
#include "tests/mocks/pipeline/mock_redundancy.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "utils/global_constants.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using namespace std;
using utils::ExtnOpenMode;

// stub for string length overflow test
namespace std
{
static bool use_make_shared_stub { false };
static bool use_make_unique_stub { false };
static int valid_make_shared_until_nullptr { 0 };
static int valid_make_unique_until_nullptr { 0 };

template <class T, class... Args>
shared_ptr<T>
make_shared_stub(Args&&... args)
{
    std::cout << "use_make_shared_stub: " << use_make_shared_stub << std::endl;
    std::cout << "valid_make_shared_until_nullptr: " << valid_make_shared_until_nullptr << std::endl;
    if (use_make_shared_stub)
    {
        if (valid_make_shared_until_nullptr > 0)
        {
            valid_make_shared_until_nullptr--;
            return shared_ptr<T>(new T(std::forward<Args>(args)...));
        }
        else
        {
            return nullptr;
        }
    }
    else
    {
        return shared_ptr<T>(new T(std::forward<Args>(args)...));
    }
}

template <class T, class... Args>
unique_ptr<T>
make_unique_stub(Args&&... args)
{
    std::cout << "use_make_unique_stub: " << use_make_unique_stub << std::endl;
    std::cout << "valid_make_unique_until_nullptr: " << valid_make_unique_until_nullptr << std::endl;
    if (use_make_unique_stub)
    {
        if (valid_make_unique_until_nullptr > 0)
        {
            valid_make_unique_until_nullptr--;
            return unique_ptr<T>(new T(std::forward<Args>(args)...));
        }
        else
        {
            return nullptr;
        }
    }
    else
    {
        return unique_ptr<T>(new T(std::forward<Args>(args)...));
    }
}
}  // namespace std

#define make_unique make_unique_stub
#define make_shared make_shared_stub
#include "pipeline/pipe_factory.cpp"

class pipe_factory_UT : public ::testing::Test
{
public:
    ara::core::pmr::polymorphic_allocator<void> allocator;

protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestSuite()
    {
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };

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
    TearDownTestSuite()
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

namespace pipe_fact_ut
{

/// @brief Unit Tests of the Pipe Factory class implementation
///
/// @page PipeFactUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PipeFact_UT
///      :id: TS_UT_PIPEFACT
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Pipe Factory Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}
/// @brief call "createKvsPipe" failure due to nullptr CBlockDriver object
TEST_F(pipe_factory_UT, createKvsPipeDriverNullptrFailure)
{
    ara::core::StringView str("test");

    use_make_shared_stub = true;

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator));

    use_make_shared_stub = false;
}

/// @brief call "createKvsPipe" failure due to nullptr Redundancy object
TEST_F(pipe_factory_UT, createKvsPipeRedundancyNullptrFailure)
{
    ara::core::StringView str("test");

    use_make_unique_stub = true;

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator));

    use_make_unique_stub = false;
}

/// @brief call "createKvsPipe" success
TEST_F(pipe_factory_UT, createKvsPipeparseconnectSuccess)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NE(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator));
}

/// @brief call "createKvsPipe", parseConfig fails
TEST_F(pipe_factory_UT, createKvsPipeparseConfigFails)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator));
}

/// @brief call "createKvsPipe", connectDriver fails
TEST_F(pipe_factory_UT, createKvsPipeparseconnectDriverFails)
{
    ara::core::StringView str("test");

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&str, 1)));
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr, pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator));
}

/// @brief call "createFsPipe" failure due to nullptr Blk2Io object
TEST_F(pipe_factory_UT, createFsPipeBlk2IoNullptrFailure)
{
    ara::core::StringView str("test");

    use_make_unique_stub = true;

    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));

    use_make_unique_stub = false;
}

/// @brief call "createFsPipe" failure due to nullptr CBlockDriver object
TEST_F(pipe_factory_UT, createFsPipeDriverNullptrFailure)
{
    ara::core::StringView str("test");

    use_make_shared_stub = true;

    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));

    use_make_shared_stub = false;
}

/// @brief call "createFsPipe" failure due to nullptr Redundancy object
TEST_F(pipe_factory_UT, createFsPipeRedundancyNullptrFailure)
{
    ara::core::StringView str("test");

    use_make_unique_stub = true;
    valid_make_unique_until_nullptr = 1;

    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));

    use_make_unique_stub = false;
}

/// @brief call "createFsPipe", parseConfig fails
TEST_F(pipe_factory_UT, createFsPipeparseConfigFails)
{

    EXPECT_CALL(*mockRedundancy, parseConfig(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));
}

/// @brief call "createFsPipe", connectDriver fails
TEST_F(pipe_factory_UT, createFsPipeparseconnectDriverFails)
{
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_EQ(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));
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
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));
}

/// @brief call "createFsPipe", success
TEST_F(pipe_factory_UT, createFsPipeSuccess)
{
    EXPECT_CALL(*mockRedundancy, parseConfig(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, connectDriver(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockRedundancy, ioctl(PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, connectPipe(_)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NE(nullptr,
              pipeline::PipeFactory::createFsPipe(
                  "", ExtnOpenMode::kTruncate | ExtnOpenMode::kBinary, config::FileStorage(utils::mocked), allocator));
}

}  //namespace pipe_fact_ut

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
