/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/per_error_domain.h"
#include "ara/per/read_accessor_impl.h"

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"

#include "tests/mocks/mock_blk2io.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_redundancy.h"
#include "tests/mocks/mock_file_lock.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_callback.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_persistency_helper.h"
#include "tests/mocks/mock_pipe_factory.h"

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

using pipeline::ExtnOpenMode;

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

    // below variable helps in differentiating Expect calls for releaseFileNameLock called in TearDown
    // it will be set true by test cases checking for stream Null cases or for Init when error is returned for failures.
    // and releaseFileNameLock call in TearDown will be deactive for them.
    bool streamNull;

protected:
    void
    ExpectInitCalls(bool aquireLock = false,
                    bool FileExist = false,
                    bool MONExist = false,
                    bool IntegrityVrified = false,
                    bool pipeCreated = false)
    {
        int redundantTotalCopies = 5;
        int redundantMinimumCopies = 3;

        EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));

        if (aquireLock)
        {
            EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(false));
            return;
        }

        if (!FileExist)
        {
            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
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

        if (IntegrityVrified)
        {
            EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*mockPerElementHelperPtr, verify(_, _, _, _)).WillOnce(Return(false));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
            return;
        }

        if (pipeCreated)
        {
            EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _)).WillOnce(Return(ByMove(make_unique<CBlk2Io>())));
        }
        else
        {
            EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _)).WillOnce(Return(ByMove(std::move(nullptr))));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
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

        accessor = make_unique<ReadAccessorImpl>();
        streamNull = false;
    }

    void
    TearDown() override
    {
        if (!streamNull)
        {
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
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
    }
};

TEST_F(ReadAccessorImplTest, Init_ResourceBusy_check)
{
    streamNull = true;
    // lock is already aquired
    // set aquireLock to false
    ExpectInitCalls(false);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(ReadAccessorImplTest, Init_kFileNotFound_check1)
{
    streamNull = true;
    // Set FIle Exists false

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config, true);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadAccessorImplTest, Init_kFileNotFound_check)
{
    streamNull = true;
    // Set FIle Exists false
    ExpectInitCalls(true, false);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadAccessorImplTest, Init_kIntegrityCorrupted_check1)
{
    streamNull = true;
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, false, false);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadAccessorImplTest, Init_kIntegrityCorrupted_check2)
{
    streamNull = true;
    // set monExists true
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, false);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadAccessorImplTest, Init_PipeCration_Failed)
{
    streamNull = true;
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, true, false);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_AtTheEnd_MovePosition_Failed)
{
    ExpectInitCalls(true, true, true, true, true);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));
    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, Init_AtTheEnd_Success)
{
    ExpectInitCalls(true, true, true, true, true);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, Init_success)
{
    // set monExists false
    // set verify Integrity to False
    ExpectInitCalls(true, true, true, true, true);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, PeekChar_nullstreamCheck)
{
    streamNull = true;
    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, PeekChar_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekChar_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, PeekChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, FailedclearRecoveredFlag)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, PeekByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekByte_fail__kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, PeekByte_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, PeekByte_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadAccessorImplTest, PeekByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadAccessorImplTest, GetChar_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, GetChar_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetChar_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, GetChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadAccessorImplTest, GetByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetByte_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, GetByte_fail)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, GetByte_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadAccessorImplTest, GetByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadAccessorImplTest, RecoverData_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->RecoverData();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, RecoverData_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, RecoverData())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->RecoverData();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, RecoverData_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, RecoverData())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->RecoverData();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadAccessorImplTest, ReadText_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadText_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadAccessorImplTest, ReadText_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadAccessorImplTest, ReadText_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadAccessorImplTest, ReadText_N_StreamReadText_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadText_N_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadText_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadAccessorImplTest, ReadBinary_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadBinary_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(4))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(4))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadBinary_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadAccessorImplTest, ReadLine_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadAccessorImplTest, ReadLine_StreamReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadAccessorImplTest, ReadLine_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

TEST_F(ReadAccessorImplTest, ReadLine_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

TEST_F(ReadAccessorImplTest, GetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_EQ(accessor->GetPosition(), 0);
}

TEST_F(ReadAccessorImplTest, GetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    ASSERT_EQ(accessor->GetPosition(), 2);
}

TEST_F(ReadAccessorImplTest, SetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->SetPosition(0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadAccessorImplTest, SetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetPosition(_)).Times(1);
    auto result = accessor->SetPosition(0);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, MovePosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadAccessorImplTest, MovePosition_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, MovePosition_kEnd_getFileSize_failure)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_TRUE(result);
}

TEST_F(ReadAccessorImplTest, IsEof_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_TRUE(accessor->IsEof());
}

TEST_F(ReadAccessorImplTest, IsEof_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, IsEof()).Times(1).WillOnce(Return(false));
    ASSERT_FALSE(accessor->IsEof());
}

TEST_F(ReadAccessorImplTest, GetSize_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, false);

    auto initRes = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_EQ(0, accessor->GetSize());
}

TEST_F(ReadAccessorImplTest, GetSize_success)
{
    ExpectInitCalls(true, true, true, true, true);

    auto result = accessor->Init("dummy", ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn, f_config);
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

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
