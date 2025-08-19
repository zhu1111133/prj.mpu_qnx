/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/file_storage/mock_file_lock.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/pipeline/mock_blk2io.h"
#include "tests/mocks/pipeline/mock_pipe_factory.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "utils/global_constants.h"

#include "ara/per/per_error_domain.h"
#include "ara/per/read_accessor_impl.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <iostream>
#include <memory>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using utils::ExtnOpenMode;

using utils::FileSystemHelper;
using utils::PerElementHelper;
using namespace ara::per;
using namespace std;

/// @brief Simple test cases for the file proxy implementation
class ReadAccessorImplTest : public ::testing::Test
{
public:
    ReadAccessorImplTest()
    { }

    config::FileStorage f_config { utils::mocked };
    std::unique_ptr<ReadAccessorImpl> accessor;
    ara::core::pmr::polymorphic_allocator<void> allocator;

    // below variable helps in differentiating Expect calls for releaseFileNameLock called in TearDown
    // it will be set true by test cases checking for stream Null cases or for Init when error is returned for failures.
    // and releaseFileNameLock call in TearDown will be deactive for them.
    bool streamNull;

protected:
    void
    ExpectInitCalls(bool aquireLock = false,
                    bool FileExist = false,
                    bool MONExist = false,
                    bool IntegrityVerified = false,
                    bool pipeCreated = false,
                    int pipeRecreated = 2 /* 0 : recreate not tried , 1 : recreate tried but not successful, 2 : recreate tried and successful */)
    {
        int redundantTotalCopies = 5;
        int redundantMinimumCopies = 3;

        EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));

        if (aquireLock)
        {
            EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(false));
            return;
        }

        if (!FileExist)
        {
            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
            return;
        }
        else
        {
            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
                .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        }

        if (MONExist)
        {
            EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
                .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
            EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
                .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
            EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillOnce(Return(redundantMinimumCopies));
            EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(redundantTotalCopies));
        }
        else
        {
            EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
                .WillOnce(Return(ara::core::nullopt));
        }

        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillOnce(Return(config::RedundancyHandling(utils::mocked)));

        if (IntegrityVerified)
        {
            EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
            return;
        }

        if (pipeCreated)
        {
            utils::ExtnOpenMode dummyOpenMode;
            if(pipeRecreated == 2)
            {
                EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
                    .Times(2)
                    .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))))
                    .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))));
            }
            else if(pipeRecreated == 1)
            {
                EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
                    .Times(2)
                    .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))))
                    .WillOnce(Return(ByMove(std::move(nullptr))));
                EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
            }
            else
            {
                EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
                    .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))));
            }
        }
        else
        {
            EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _)).WillOnce(Return(ByMove(std::move(nullptr))));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
            return;
        }
    }

    void
    SetUp() override
    {
        // create a mock objects and expect calls required to test ReadAccessorImpl
        mockFileLockPtr = new MockFileLock();
        mockPipeFactoryPtr = new MockPipeFactory();
        mockBlk2IoPtr = new MockBlk2Io();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
        mockFileStateInfoPtr = new MockFileStateInfo();

        accessor = make_unique<ReadAccessorImpl>();
        streamNull = false;
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };
    }

    void
    TearDown() override
    {
        if (!streamNull)
        {
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
        }

        // delete the smart pointer of ReadAccessorImpl to control over the verification of releaseFileNameLock() which
        // is the part of ~ReadAccessorImpl()
        accessor.reset();

        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockBlk2IoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileLockPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));

        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigFileStoragePtr.reset();
        delete mockPersistencyHelper;
        delete mockBlk2IoPtr;
        delete mockFileLockPtr;
        delete mockPipeFactoryPtr;
        delete mockFileSystemHelperPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyCallbackPtr;
        delete mockFileStateInfoPtr;
    }

    // Helper function calling accessor->Init() to reduce code duplication in tests
    ara::core::Result<void>
    CallAccessorInit(ExtnOpenMode mode)
    {
        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        return accessor->Init(
            "dummy", mode, f_config, std::make_shared<file_storage::FileStateInfo>("", sizeObserver), CheckValidity::ENABLE);
    };
};

namespace read_accessor_ut
{

/// @brief Unit tests for read accessor
///
/// @page ReadAccessorUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ReadAccessor
///      :id: TS_UT_READ_ACCESSOR
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  ReadAccessor implementation together with its funcitons are tested.
///
/// @endverbatim
/// @}

/// @brief Tests the initializer of the ReadAccessor to make sure that an error
/// return code is given if:
///
/// * No file lock is acquired
/// * The file is not found
/// * Integrity checks have failed
/// * The pipe creation has failed
/// * Opened at the end of a file and cursor moved
///
/// Also checks that the accessor works as expected when opened with
/// kAtTheBeginning & kAtTheEnd.
TEST_F(ReadAccessorImplTest, Init_ResourceBusy_check)
{
    streamNull = true;
    // lock is already acquired
    // set acquireLock to false
    ExpectInitCalls(false);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(ReadAccessorImplTest, Init_kFileNotFound_check1)
{
    streamNull = true;
    // Set FIle Exists false

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));

    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto result = accessor->Init("dummy",
                                 ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn,
                                 f_config,
                                 std::make_shared<file_storage::FileStateInfo>("", sizeObserver),
                                 CheckValidity::ENABLE,
                                 true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadAccessorImplTest, Init_kFileNotFound_check)
{
    streamNull = true;
    // Set FIle Exists false

    ExpectInitCalls(true, false);
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadAccessorImplTest, Init_kIntegrityCorrupted_check1)
{
    streamNull = true;
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, false, false);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadAccessorImplTest, Init_kIntegrityCorrupted_check2)
{
    streamNull = true;
    // set monExists true
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, false);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadAccessorImplTest, Init_PipeCration_Failed)
{
    streamNull = true;
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, true, false);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_AtTheEnd_MovePosition_Failed)
{
    ExpectInitCalls(true, true, true, true, true, 0);
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));
    auto result = CallAccessorInit(ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_AtTheEnd_Success)
{
    ExpectInitCalls(true, true, true, true, true);
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = CallAccessorInit(ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, Init_success)
{
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, true, true);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, Init_success_with_skipping_validity_check)
{
    // don't use ExpectInitCalls(...) to avoid having to complicate the setup for it
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    utils::ExtnOpenMode dummyOpenMode;
    EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))))
        .WillOnce(Return(ByMove(make_unique<CBlk2Io>(StringView("dummy"), dummyOpenMode, allocator))));

    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto result = accessor->Init("dummy",
                                 ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn,
                                 f_config,
                                 std::make_shared<file_storage::FileStateInfo>("", sizeObserver),
                                 CheckValidity::SKIP);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, Init_GetFileSizeFail_check)
{
    ExpectInitCalls(true, true, true, true, true, 0);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_GetCharFailInternal_check)
{
    ExpectInitCalls(true, true, true, true, true, 0);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_GetCharFailValidation_check)
{
    ExpectInitCalls(true, true, true, true, true, 0);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, Init_GetCharSuccess_check)
{
    ExpectInitCalls(true, true, true, true, true, 0);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_PipeRecreateFail)
{
    streamNull = true;
    ExpectInitCalls(true, true, true, true, true, 1);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_PipeRecreateSuccess)
{
    streamNull = true;
    ExpectInitCalls(true, true, true, true, true, 2);
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(3)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief Checks that the Accessor returns the correct error codes from the
/// `PeekByte`, `PeekChar`, `GetByte` and `GetChar` method with the following
/// conditions:
/// * Null case in stream
/// * kValidationFailed is returned from IO
/// * Error is returned from IO
///
/// Success when no errors are returned and testing wether the registered
/// callback function is called when the recovered flag is set.
TEST_F(ReadAccessorImplTest, PeekChar_nullstreamCheck)
{
    streamNull = true;
    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, PeekChar_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekChar_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, PeekChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, FailedclearRecoveredFlag)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, PeekByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekByte_fail__kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, PeekByte_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekByte_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadAccessorImplTest, PeekByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadAccessorImplTest, GetChar_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, GetChar_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetChar_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, GetChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, GetByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetByte_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, GetByte_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetByte_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadAccessorImplTest, GetByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadAccessorImplTest, RecoverData_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->RecoverData();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, RecoverData_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->RecoverData();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, RecoverData_StreamRecoverData_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, RecoverData())
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->RecoverData();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, RecoverData_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, RecoverData())
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->RecoverData();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

/// @brief For the `ReadText` and `ReadBinary` methods checks the correct
/// error codes are returned when:
/// * Null case in stream
/// * kValidationFailed is returned from IO
/// * Error is returned from IO
///
/// Success when no errors are returned and testing wether the registered
/// callback function is called when the recovered flag is set.
///
/// All tests are repeated calling the method with the optional parameter
/// to specify a maximum number of items to read.
TEST_F(ReadAccessorImplTest, ReadText_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadText();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, ReadText_StreamReadText_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadText_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadAccessorImplTest, ReadText_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText()).WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadAccessorImplTest, ReadText_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadText(6);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, ReadText_N_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadAccessorImplTest, ReadText_N_StreamReadText_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadText_N_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_)).WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadAccessorImplTest, ReadBinary_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadBinary();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, ReadBinary_StreamReadBinary_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadBinary_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadBinary(4);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_StreamReadBinary_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(4))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(4))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

/// @brief Tests the ReadLine method using the \\n
/// error codes are returned when:
/// * Null case in stream
/// * kValidationFailed is returned from IO
/// * Error is returned from IO
///
/// Success when no errors are returned and testing wether the registered
/// callback function is called when the recovered flag is set.
TEST_F(ReadAccessorImplTest, ReadLine_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadLine('\n');
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadAccessorImplTest, ReadLine_StreamReadLine_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadLine_StreamReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadLine_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

TEST_F(ReadAccessorImplTest, ReadLine_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

/// @brief Tests the `GetPosition` returns a position correctly and gives the
/// expected result if null cases in stream
TEST_F(ReadAccessorImplTest, GetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_EQ(accessor->GetPosition(), 0);
}

TEST_F(ReadAccessorImplTest, GetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    ASSERT_EQ(accessor->GetPosition(), 2);
}

/// @brief Tests `SetPosition` returns position
/// expected result if null cases in stream
TEST_F(ReadAccessorImplTest, SetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->SetPosition(0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadAccessorImplTest, SetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetPosition(_));
    auto result = accessor->SetPosition(0);
    ASSERT_TRUE(result);
}

/// @brief Tests the `MovePosition` method and works as expected with
/// opening at kBeginning & KEnd,
/// expected result if null cases in stream.
TEST_F(ReadAccessorImplTest, MovePosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadAccessorImplTest, MovePosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, MovePosition_kEnd_getFileSize_failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, MovePosition_kEnd_MovePosition_failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadAccessorImplTest, MovePosition_kEnd_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_TRUE(result);
}

/// @brief Tests the `IsEof` & `GetSize` works as expected
TEST_F(ReadAccessorImplTest, IsEof_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_TRUE(accessor->IsEof());
}

TEST_F(ReadAccessorImplTest, IsEof_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, IsEof()).WillOnce(Return(false));
    ASSERT_FALSE(accessor->IsEof());
}

TEST_F(ReadAccessorImplTest, GetSize_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_EQ(0, accessor->GetSize());
}

TEST_F(ReadAccessorImplTest, GetSize_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto result = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(result);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetSize()).WillOnce(Return(100ULL));
    EXPECT_EQ(100ULL, accessor->GetSize());
}

class ReadAccessorAbortTest : public ::testing::Test
{
protected:
    ReadAccessorAbortTest() noexcept : readAccessor {}
    { }

    ~ReadAccessorAbortTest() noexcept override = default;

    void
    SetUp() final
    {
        mockPersistencyHelper = new MockPersistencyHelper();
    }

    void
    TearDown() final
    {
        delete mockPersistencyHelper;
    }

    ReadAccessorImpl readAccessor;
};

/// @brief Verify that PeekChar() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, PeekCharAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.PeekChar();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that PeekByte() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, PeekByteAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.PeekByte();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetChar() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, GetCharAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.GetChar();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetByte() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, GetByteAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.GetByte();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ReadText() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, ReadTextAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.ReadText();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ReadText(uint64_t) aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, ReadText_N_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.ReadText(5);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ReadBinary() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, ReadBinaryAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.ReadBinary();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ReadBinary(uint64_t) aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, ReadBinary_N_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.ReadBinary(4);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ReadLine(char) aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, ReadLineAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.ReadLine('\n');
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetSize() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, GetSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.GetSize();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that GetPosition() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, GetPositionAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.GetPosition();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetPosition() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, SetPositionAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.SetPosition(5);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that MovePosition() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, MovePositionAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.MovePosition(ara::per::Origin::kBeginning, 5);
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that IsEof() aborts if persistency is not initialized
TEST_F(ReadAccessorAbortTest, IsEofAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readAccessor.IsEof();
    } };
    EXPECT_DEATH(operation(), ".*");
}

}  // namespace read_accessor_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
