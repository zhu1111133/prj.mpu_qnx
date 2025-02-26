/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <iostream>
#include <memory>

#define private public
#define protected public
// Ara Per Component Files under Test
#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/read_accessor_impl.h"
#include "ara/per/read_write_accessor_impl.h"
#include "ara/per/recovery.h"
#include "ara/per/update.h"
#undef private
#undef protected

// helper files
#include "tests/common/filesystem.h"

// dependent files without mocks
#include "ara/core/pmr/memory_resource.h"
#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"

// files to access error domains
#include "utils/global_constants.h"
#include "utils/persistency_helper.h"

#include "ara/per/per_error_domain.h"

// mocks
#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/file_storage/mock_file_lock.h"
#include "tests/mocks/file_storage/mock_file_state_info.h"
#include "tests/mocks/persistency/mock_iversion_persistency.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_container.h"
#include "tests/mocks/persistency/mock_persistency_file_storage.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/persistency/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/pipeline/mock_blk2io.h"
#include "tests/mocks/pipeline/mock_pipe_factory.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

//---------------------------------------------------------------------------------------------------------------

using ara::per::PerErrc;
using persistency::cleanUpPersistencyStorageInfo;
using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::PersistencyContainer;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using utils::ExtnOpenMode;
using utils::FileSystemHelper;
using utils::PerElementHelper;

using namespace std;

/// @brief The Abort Message
const std::string kAbortMessage { "Persistency not initialized" };

//---------------------------------------------------------------------------------------------------------------

PersistencyContainer::FsMapT fsMap;
PersistencyContainer::KvsMapT kvsMap;

namespace testing
{

namespace AraPer
{
//------------------------------TESTING ReadAccessorImpl and ReadWriteAccessorImpl--------------------------------

/// @brief Simple test cases for the file proxy implementation
class CT_AraPer : public ::testing::Test
{
public:
    CT_AraPer()
    { }

    std::unique_ptr<ara::per::ReadAccessorImpl> rdAccessor;
    std::unique_ptr<ara::per::ReadWriteAccessorImpl> rdwrtaccessor;

    config::FileStorage mockedFileStorage { utils::mocked };
    config::KeyValueStorage mockedKeyValueStorage { utils::mocked };

protected:
    void
    SetUp() override
    {
        // create a mock objects and expect calls required to test ReadAccessorImpl and ReadWriteAccessorImmpl
        mockFileLockPtr = new MockFileLock();
        mockBlk2IoPtr = new MockBlk2Io();
        mockPipeFactoryPtr = new MockPipeFactory();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();

        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };

        auto stream1 = std::make_unique<pipeline::CBlk2Io>(
            ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator);
        auto stream2 = std::make_unique<pipeline::CBlk2Io>(
            ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator);
        auto stream3 = std::make_unique<pipeline::CBlk2Io>(
            ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator);

        EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillRepeatedly(Return(StringView("test")));
        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(Return(config::RedundancyHandling(utils::mocked)));
        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(Return(config::RedundancyHandling(utils::mocked)));
        EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
            .WillRepeatedly(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
        EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillRepeatedly(Return(2));
        EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillRepeatedly(Return(3));

        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .Times(2)
            .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockPerElementHelperPtr, verify(_, 2, 3, true)).Times(2).WillRepeatedly(Return(true));

        EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
            .Times(3)
            .WillOnce(Return(ByMove(std::move(stream1))))
            .WillOnce(Return(ByMove(std::move(stream2))))
            .WillOnce(Return(ByMove(std::move(stream3))));
        EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(2).WillRepeatedly(Return(true));

        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
            .WillOnce(Return(ara::core::Result<uint64_t>(0U)));
        EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
        EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
        EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
            .Times(2)
            .WillOnce(Return(0U))
            .WillOnce(Return(0U));

        // Create a object of read rdAccessor to test the methods of it
        rdAccessor = make_unique<ara::per::ReadAccessorImpl>();
        rdwrtaccessor = make_unique<ara::per::ReadWriteAccessorImpl>();  // create a object of unique pointer of

        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        auto fileStateInfo = std::make_shared<file_storage::FileStateInfo>("", sizeObserver);

        // ReadWriteAccessorImpl class to test its method
        auto result = rdAccessor->Init("dummy",
                                       ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn,
                                       mockedFileStorage,
                                       fileStateInfo,
                                       CheckValidity::ENABLE);
        ASSERT_TRUE(result.HasValue());

        auto result1 = rdwrtaccessor->Init("dummy",
                                           ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn,
                                           mockedFileStorage,
                                           sizeObserver,
                                           fileStateInfo,
                                           CheckValidity::ENABLE);

        ASSERT_TRUE(result1.HasValue());
        //------------------------------------------------------------------------------------------------------------------
    }

    void
    TearDown() override
    {
        EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(2);
        EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _))
            .WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
        // delete the smart pointer of ReadAccessorImpl to control over the verification of releaseFileNameLock() which
        // is the part of ~ReadAccessorImpl()
        rdAccessor.reset();
        rdwrtaccessor.reset();
        delete mockPersistencyHelper;
        delete mockBlk2IoPtr;
        delete mockFileLockPtr;
        delete mockPipeFactoryPtr;
        delete mockFileSystemHelperPtr;
        delete mockPerElementHelperPtr;
        delete mockFileStateInfoPtr;

        mockConfigConfigPtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        mockConfigRedundancyHandlingChecksumPtr.reset();

        Mock::VerifyAndClearExpectations(mockBlk2IoPtr);
        Mock::VerifyAndClearExpectations(mockFileLockPtr);
        Mock::VerifyAndClearExpectations(mockIVersionPersistencyPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyKvsStoragePtr);
        Mock::VerifyAndClearExpectations(mockPersistencyFileStoragePtr);
        Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr);
        Mock::VerifyAndClearExpectations(mockPersistencyPtr);
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        Mock::VerifyAndClearExpectations(mockFileStateInfoPtr);
        Mock::VerifyAndClearExpectations(mockSizeObserverPtr);
        Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get());
        Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
        Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get());
        Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get());
        Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingChecksumPtr.get());

        kvsMap.clear();
        fsMap.clear();
    }

    static void
    SetUpTestSuite()
    {
        mockIVersionPersistencyPtr = new MockIVersionPersistency();
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockPersistencyPtr = new MockPersistency();
        mockSizeObserverPtr = new MockSizeObserver();
    }

    static void
    TearDownTestSuite()
    {
        delete mockIVersionPersistencyPtr;
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
        delete mockPersistencyCallbackPtr;
        delete mockPersistencyContainerPtr;
        delete mockPersistencyPtr;
        delete mockSizeObserverPtr;
    }

    static void
    callback(const ara::core::InstanceSpecifier&, ara::core::String)
    { }

    static void
    callbackRecovery(const ara::core::InstanceSpecifier&,
                     ara::per::RecoveryReportKind,
                     ara::core::Vector<ara::core::String>,
                     ara::core::Vector<uint8_t>) noexcept
    { }
};

TEST_F(CT_AraPer, PeekChar_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, PeekChar_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, PeekChar_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->PeekChar();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, PeekChar_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, PeekByte_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, PeekByte_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, PeekByte_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->PeekByte();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, PeekByte_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->PeekByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, GetChar_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, GetChar_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, GetChar_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->GetChar();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, GetChar_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetChar();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, GetByte_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, GetByte_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, GetByte_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->GetByte();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, GetByte_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->GetByte();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

//------------ReadText--------------------------------------------------------------------------------------------------

TEST_F(CT_AraPer, ReadText_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ReadText_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, ReadText_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->ReadText();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ReadText_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

//------------------------------ReadText_N-------------------------

TEST_F(CT_AraPer, ReadText_N_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ReadText_N_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, ReadText_N_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->ReadText(2);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ReadText_N_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadText(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, ReadBinary_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ReadBinary_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, ReadBinary_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->ReadBinary();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ReadBinary_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

//------------------------------ReadBinary_N-------------------------

TEST_F(CT_AraPer, ReadBinary_N_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ReadBinary_N_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, ReadBinary_N_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->ReadBinary(2);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ReadBinary_N_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadBinary(2);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, ReadLine_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadLine('\n');
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ReadLine_kValidationFailed_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Invoke(callbackRecovery));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadLine('\n');
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, ReadLine_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->ReadLine('\n');
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ReadLine_kIsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(ara::per::PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, ioctl(pipeline::PipeIoctl::REOPEN, _));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = rdAccessor->ReadLine('\n');
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kIsEof);
}

TEST_F(CT_AraPer, GetPosition_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(0));
    auto coun = rdAccessor->GetPosition();
    EXPECT_EQ(coun, 0);
}

TEST_F(CT_AraPer, SetPosition_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->SetPosition(0);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, SetPosition_kInvalidPosition_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetPosition(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kInvalidPosition)));
    auto res = rdAccessor->SetPosition(0);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kInvalidPosition);
}

TEST_F(CT_AraPer, MovePosition_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdAccessor->MovePosition(ara::per::Origin::kBeginning, 0);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, MovePosition_kInvalidPosition_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kInvalidPosition)));
    auto res = rdAccessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kInvalidPosition);
}

TEST_F(CT_AraPer, IsEof_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, IsEof()).Times(1).WillOnce(Return(false));
    ASSERT_FALSE(rdAccessor->IsEof());
}

TEST_F(CT_AraPer, GetSize_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetSize()).WillOnce(Return(100ULL));
    EXPECT_EQ(100ULL, rdAccessor->GetSize());
}

TEST_F(CT_AraPer, WriteText_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        rdwrtaccessor->WriteText("temp");
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, WriteText_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    auto res = rdwrtaccessor->WriteText("temp");
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, WriteBinary_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, WriteBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));
    auto res = rdwrtaccessor->WriteBinary(sb);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, WriteBinary_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::core::Byte buffer[10];
        ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));
        auto res = rdwrtaccessor->WriteBinary(sb);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, operator1)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    ara::core::String p = "some value is written";
    *rdwrtaccessor << p;
}

TEST_F(CT_AraPer, SyncToFile_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)))
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    rdwrtaccessor->m_fileSyncRequired = true;
    auto res = rdwrtaccessor->SyncToFile();
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, SyncToFile_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());
    rdwrtaccessor->m_fileSyncRequired = true;
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        auto res = rdwrtaccessor->SyncToFile();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, SetFileSize_kPhysicalStorageFailure_check)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetFileSize(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    auto res = rdwrtaccessor->SetFileSize(3);
    ASSERT_FALSE(res);
    EXPECT_EQ(res.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, SetFileSize_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        auto res = rdwrtaccessor->SetFileSize(3);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, RegisterApplicationDataUpdateCallback_check)
{
    EXPECT_CALL(*mockPersistencyCallbackPtr, RegisterApplicationDataUpdateCallback(_)).Times(1);
    ara::per::RegisterApplicationDataUpdateCallback(callback);
}

TEST_F(CT_AraPer, RegisterRecoveryReportCallback_check)
{
    EXPECT_CALL(*mockPersistencyCallbackPtr, RegisterRecoveryReportCallback(_)).Times(1);
    ara::per::RegisterRecoveryReportCallback(callbackRecovery);
}

TEST_F(CT_AraPer, updatePersistency_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::UpdatePersistency();
    } };

    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, updatePersistency_kResourceBusy)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));

    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(1);

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, updatePersistency_kPhysicalStorageFailure)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));

    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, updatePersistency_kIntegrityCorrupted)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kIntegrityCorrupted)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));

    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(CT_AraPer, updatePersistency_kValidationFailed)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_))
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(2).WillRepeatedly(Return(false));

    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, updatePersistency_doubleUpdateSkipped)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    fsMap["proc/fs0"] = make_FileStorage(config::FileStorage { utils::mocked });
    fsMap["proc/fs1"] = make_FileStorage(config::FileStorage { utils::mocked });
    fsMap["proc/fs2"] = make_FileStorage(config::FileStorage { utils::mocked });
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyFileStoragePtr, acquireLock(_)).Times(3).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(_)).Times(3).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, isInstalled()).Times(3).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, isInstalled()).Times(3).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, update(_)).Times(0);
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, update(_)).Times(0);
    EXPECT_CALL(*mockIVersionPersistencyPtr, cleanUpPersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(3);
    EXPECT_CALL(*mockIVersionPersistencyPtr, savePersistencyStorageInfo()).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    // Call
    auto result = ara::per::UpdatePersistency();

    // Check
    ASSERT_TRUE(result);
}

TEST_F(CT_AraPer, ResetPersistency_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetPersistency();
    } };

    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ResetPersistency_kResourceBusy)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .WillOnce(Return(true))
        .WillOnce(Return(false));

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    EXPECT_CALL(*mockPersistencyKvsStoragePtr, releaseLock()).Times(1);

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, ResetPersistency_kPhysicalStorageFailure)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installAllStorages()).WillOnce(Return(Result<void>::FromValue()));

    // Setup
    kvsMap["proc/kvs0"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs1"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });
    kvsMap["proc/kvs2"] = make_KvsStorage(config::KeyValueStorage { utils::mocked });

    // Expectations
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, acquireLock(persistency::IPersistencyStorage::ELockRequestType::normal))
        .Times(3)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, remove())
        .WillOnce(Return(Result<void>::FromValue()))
        .WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kPhysicalStorageFailure)));

    EXPECT_CALL(*mockPersistencyContainerPtr, getFsMap()).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvsMap()).WillRepeatedly(ReturnRef(kvsMap));

    EXPECT_CALL(*mockPersistencyPtr, unloadConfig()).WillOnce(Return());

    // Call
    auto result = ara::per::ResetPersistency();

    // Check
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, OpenFileStorage_kStorageNotFound)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(CT_AraPer, OpenFileStorage_kResourceBusy)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));
    EXPECT_CALL(*mockPersistencyFileStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<FileStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, OpenFileStorage_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::OpenFileStorage(ara::core::InstanceSpecifier("key1"));
    } };

    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, RecoverAllFiles_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::RecoverAllFiles(ara::core::InstanceSpecifier("key1"));
    } };

    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, RecoverAllFiles_kStorageNotFound)
{
    auto fsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(fsInstSpec)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::RecoverAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(CT_AraPer, ResetAllFiles_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetAllFiles(ara::core::InstanceSpecifier("key1"));
    } };

    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ResetAllFiles_kStorageNotFound)
{
    auto fsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(fsInstSpec)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::ResetAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(CT_AraPer, ResetAllFiles_kPhysicalStorageFailure)
{
    auto fsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(fsInstSpec)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));

    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    auto result = ara::per::ResetAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ResetAllFiles_kResourceBusy)
{
    auto fsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(fsInstSpec)).WillRepeatedly(Return(mockedFileStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyFileStorage> perFs = make_FileStorage(mockedFileStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getFs(An<StringView>())).WillOnce(Return(perFs));

    EXPECT_CALL(*mockPersistencyFileStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::ResetAllFiles(fsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, GetCurrentFileStorageSize_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::GetCurrentFileStorageSize(ara::core::InstanceSpecifier { "instance_specifier" });
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, OpenKeyValueStorage_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ResetKeyValueStorage_Aborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::ResetKeyValueStorage(ara::core::InstanceSpecifier("key1"));
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, OpenKeyValueStorage_kStorageNotFound)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(CT_AraPer, OpenKeyValueStorage_kResourceBusy)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, OpenKeyValueStorage_kPhysicalStorageFailure)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kPhysicalStorageFailure)));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, OpenKeyValueStorage_kIntegrityCorrupted)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kIntegrityCorrupted)));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(CT_AraPer, OpenKeyValueStorage_kValidationFailed)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockPersistencyPtr, installStorage(_, _)).WillOnce(Return(Result<void>::FromValue()));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, Open())
        .WillOnce(Return(Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kValidationFailed)));

    auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("key1"));

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(CT_AraPer, RecoverKeyValueStorageAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::RecoverKeyValueStorage(ara::core::InstanceSpecifier { "doesntmatter" });
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(CT_AraPer, ResetKeyValueStorage_kStorageNotFound)
{
    auto kvsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(kvsInstSpec)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));
    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(ara::core::nullopt));

    auto result = ara::per::ResetKeyValueStorage(kvsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kStorageNotFound);
}

TEST_F(CT_AraPer, ResetKeyValueStorage_kPhysicalStorageFailure)
{
    auto kvsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(kvsInstSpec)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset())
        .WillOnce(Return(Result<void>::FromError(PerErrc::kPhysicalStorageFailure)));

    auto result = ara::per::ResetKeyValueStorage(kvsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kPhysicalStorageFailure);
}

TEST_F(CT_AraPer, ResetKeyValueStorage_kResourceBusy)
{
    auto kvsInstSpec = ara::core::InstanceSpecifier("key1");

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(kvsInstSpec)).WillRepeatedly(Return(mockedKeyValueStorage));
    EXPECT_CALL(*mockPersistencyPtr, loadConfig()).WillOnce(Return(Result<bool>::FromValue(false)));

    std::shared_ptr<IPersistencyKvsStorage> perKvs = make_KvsStorage(mockedKeyValueStorage);
    EXPECT_CALL(*mockPersistencyContainerPtr, getKvs(An<StringView>())).WillOnce(Return(perKvs));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, reset()).WillOnce(Return(Result<void>::FromError(PerErrc::kResourceBusy)));

    auto result = ara::per::ResetKeyValueStorage(kvsInstSpec);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kResourceBusy);
}

TEST_F(CT_AraPer, GetCurrentKeyValueStorageSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        ara::per::GetCurrentKeyValueStorageSize(ara::core::InstanceSpecifier { "instance_specifier" });
    } };

    EXPECT_DEATH(operation(), ".*");
}

//-------------------------------------------------------------------------------------------------------------------

}  // namespace AraPer
}  // namespace testing

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
