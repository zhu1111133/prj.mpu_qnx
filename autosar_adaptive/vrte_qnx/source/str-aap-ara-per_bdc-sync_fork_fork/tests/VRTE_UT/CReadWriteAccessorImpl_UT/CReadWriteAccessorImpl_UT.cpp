/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

// tests.cpp
#include "utils/global_constants.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <iostream>
#include <limits>
#include <memory>

#define private public
#define protected public
#include "ara/per/read_write_accessor_impl.h"
#undef private
#undef protected

// mocks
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

#include "tests/mocks/mock_logging.h"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using utils::ExtnOpenMode;
using utils::FileSystemHelper;
using utils::PerElementHelper;

using namespace ara::per;
using namespace std;

/// @brief Simple test cases for the file proxy implementation
class ReadWriteAccessorImplTest : public ::testing::Test
{
public:
    ReadWriteAccessorImplTest()
    { }

    config::FileStorage f_config { utils::mocked };
    std::unique_ptr<ReadWriteAccessorImpl> accessor;
    ara::core::pmr::polymorphic_allocator<void> allocator;

    // below variable helps in differentiating Expect calls for
    // releaseFileNameLock called in TearDown it will be set true by test cases
    // checking for stream Null cases or for Init when error is returned for
    // failures. and releaseFileNameLock call in TearDown will be deactive for
    // them.
    bool streamNull;

    void
    ExpectInitCalls(bool aquireLock = false,
                    bool MONExist = false,
                    bool FileExist = false,
                    bool setup = false,
                    bool reserve = false,
                    bool IntegrityVrified = false,
                    bool setSize = false,
                    bool IniReserve = false,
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

        if (!FileExist)
        {

            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
            if (!setup)
            {
                EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(false));
                EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
                return;
            }
            else if (setup && (!reserve))
            {
                EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
                EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
                return;
            }
            else
            {
                EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
            }
        }
        else
        {
            EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
                .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        }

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

        if (!setSize)
        {
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
            return;
        }

        if (!IniReserve)
        {
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
            return;
        }

        if (pipeCreated)
        {
            EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
                .WillOnce(Return(ByMove(make_unique<CBlk2Io>(
                    ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator))));
        }
        else
        {
            EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _)).WillOnce(Return(ByMove(std::move(nullptr))));
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
            return;
        }
    }

protected:
    static void
    SetUpTestSuite()
    {
        mockSizeObserverPtr = new MockSizeObserver();
    }

    static void
    TearDownTestSuite()
    {
        delete mockSizeObserverPtr;
    }

    void
    SetUp() override
    {
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };
        mockFileLockPtr = new MockFileLock();
        mockPipeFactoryPtr = new MockPipeFactory();
        mockFileStateInfoPtr = new MockFileStateInfo();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockBlk2IoPtr = new MockBlk2Io();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();

        accessor = make_unique<ReadWriteAccessorImpl>();  // create a object of
                                                          // unique pointer of
                                                          // ReadWriteAccessorImpl
                                                          // class to test its method

        streamNull = false;
    }

    void
    TearDown() override
    {
        if (!streamNull)
        {
            EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);
        }
        // delete the smart pointer of ReadWriteAccessorImpl to control over the
        // verification of releaseFileNameLock() and SyncToFile() which is the part
        // of ~ReadWriteAccessorImpl()
        accessor.reset();

        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockBlk2IoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileLockPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileStateInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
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
        delete mockFileStateInfoPtr;
        delete mockFileSystemHelperPtr;
        delete mockPerElementHelperPtr;
        delete mockPersistencyCallbackPtr;
    }

    // Helper function calling accessor->Init() to reduce code duplication in tests
    ara::core::Result<void>
    CallAccessorInit(ExtnOpenMode mode)
    {
        auto sizeObserver = makeSizeObserver(f_config);
        return accessor->Init("dummy",
                              mode,
                              f_config,
                              sizeObserver,
                              std::make_shared<file_storage::FileStateInfo>("", sizeObserver),
                              CheckValidity::ENABLE);
    };
};

namespace read_write_accessor_ut
{

/// @brief Unit tests for ReadWriteAccessor class
///
/// @page ReadWriteAccessorUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ReadWriteAccessor
///      :id: TS_UT_READ_WRITE_ACCESSOR
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  ReadWriteAccessor implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

TEST_F(ReadWriteAccessorImplTest, Init_ResourceBusy_check)
{
    streamNull = true;
    // lock is already aquired
    // set aquireLock to false
    ExpectInitCalls(false);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kResourceBusy);
}

TEST_F(ReadWriteAccessorImplTest, Init_SetupFail_check)
{
    streamNull = true;

    // lock successfull
    // No Mon Exists
    // File Not Exists
    // setup failed
    ExpectInitCalls(true, false, false, false);
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_Setup_resourcereserve_check)
{
    streamNull = true;

    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_Setup_resourceconfirm_check)
{
    streamNull = true;

    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));
    EXPECT_CALL(*mockFileLockPtr, releaseFileNameLock(_)).Times(1);

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_Integrity_check)
{
    streamNull = true;

    // lock successfull
    // Mon Exists
    // File Not Exists
    // setup sucess
    // Integrity failed
    ExpectInitCalls(true, true, false, true, true, false);
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadWriteAccessorImplTest, Init_SetCurrentSizeFail_check)
{
    streamNull = true;

    // lock successfull
    // Mon Exists
    // File Not Exists
    // setup sucess
    // Integrity sucessfull
    // Set the current actual size failed
    ExpectInitCalls(true, true, false, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_ReserveIniFileFail_check)
{
    streamNull = true;

    // lock successfull
    // Mon Exists
    // File Not Exists
    // setup sucess
    // Integrity sucessfull
    // Reserve initial file group size failed
    ExpectInitCalls(true, true, false, true, true, true, true, false, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_PipeCreationFail_check)
{
    streamNull = true;

    // lock successfull
    // Mon Exists
    // File Not Exists
    // setup sucess
    // Integrity sucessfull
    // pipe creation failed
    ExpectInitCalls(true, true, false, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_ConfirmIniFileFail_check)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_GetFileSizeFail_check)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_Success)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);
}

TEST_F(ReadWriteAccessorImplTest, Init_success_with_skipping_validity_check)
{
    // don't use ExpectInitCalls(...) to avoid having to complicate the setup for it

    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillOnce(Return("dummyPortName"));
    EXPECT_CALL(*mockFileLockPtr, acquireFileNameLock(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_CALL(*mockPipeFactoryPtr, createFsPipe(_, _, _, _))
        .WillOnce(Return(ByMove(
            make_unique<CBlk2Io>(ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator))));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto sizeObserver = makeSizeObserver(f_config);
    auto result = accessor->Init("dummy",
                                 ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn,
                                 f_config,
                                 sizeObserver,
                                 std::make_shared<file_storage::FileStateInfo>("", sizeObserver),
                                 CheckValidity::SKIP);
    ASSERT_TRUE(result);
}

TEST_F(ReadWriteAccessorImplTest, Init_FxistsFileEof_Success)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);
}

TEST_F(ReadWriteAccessorImplTest, Init_truncate_Sucess)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kTruncate | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);
}

TEST_F(ReadWriteAccessorImplTest, Init_AtTheEnd_MovePosition_Failed)
{
    // Lock successful
    // Mon Exists
    // File Exists
    // Setup not required but set to true
    // Integrity successful
    // Pipe creation successful
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_AtTheEnd_Success)
{
    // Lock successfull
    // Mon Exists
    // File Exists
    // Setup not required but set to true
    // Integrity successful
    // Pipe creation successful
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);
}

TEST_F(ReadWriteAccessorImplTest, Init_Append_Success)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);
}

TEST_F(ReadWriteAccessorImplTest, Init_Get_Failed)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_MoveaftGet_Failed)
{
    // lock successfull
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity sucessfull
    // pipe creation sucessfull
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_EQ(initRes.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, Init_Fail_ValidationFailed)
{
    // lock successful
    // Mon Exists
    // File  Exists
    // setup not required but set to true
    // Integrity successful
    // pipe creation successful
    // pipe reading failed validation
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2U);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    EXPECT_FALSE(initRes.HasValue());
}

TEST_F(ReadWriteAccessorImplTest, WriteText_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    ara::core::StringView s("sometext");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->WriteText(s);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteText_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        ara::core::StringView s("sometext");
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->WriteText(s);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, WriteText_calculateSizeError)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(std::numeric_limits<int64_t>::max()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(std::numeric_limits<uint64_t>::max()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    ara::core::StringView s("sometext");
    auto result = accessor->WriteText(s);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

TEST_F(ReadWriteAccessorImplTest, WriteText_StreamWriteText_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    ara::core::StringView s("sometext");
    auto result = accessor->WriteText(s);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteText_Reserve_Fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    ara::core::StringView s("sometext");
    auto result = accessor->WriteText(s);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteText_confirm_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    ara::core::StringView s("sometext");
    auto result = accessor->WriteText(s);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteText_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    ara::core::StringView s("sometext");
    ASSERT_TRUE(accessor->WriteText(s));
}

TEST_F(ReadWriteAccessorImplTest, WriteText_sizenochange_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(500U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(500)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(100U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    ara::core::StringView s("sometext");
    ASSERT_TRUE(accessor->WriteText(s));
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->WriteBinary(sb);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        ara::core::Byte buffer[10];
        ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->WriteBinary(sb);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_calculateSizeError)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(std::numeric_limits<int64_t>::max()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(std::numeric_limits<uint64_t>::max()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());

    auto result = accessor->WriteBinary(sb);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_StreamWriteBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockBlk2IoPtr, WriteBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    auto result = accessor->WriteBinary(sb);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_reserve_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    auto result = accessor->WriteBinary(sb);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_confirm_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockBlk2IoPtr, WriteBinary(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    auto result = accessor->WriteBinary(sb);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockBlk2IoPtr, WriteBinary(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    ASSERT_TRUE(accessor->WriteBinary(sb));
}

TEST_F(ReadWriteAccessorImplTest, WriteBinary_sizenochange_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(500U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(500)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(100U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockBlk2IoPtr, WriteBinary(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    ara::core::Byte buffer[10];
    ara::core::Span<ara::core::Byte> sb(buffer, sizeof(buffer));

    ASSERT_TRUE(accessor->WriteBinary(sb));
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_calculateSizeError)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(std::numeric_limits<int64_t>::max()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(std::numeric_limits<uint64_t>::max()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_Reserve_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_Confirm_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_Sucess)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, InsertionOperator_sizenochange_Sucess)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(500U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(500)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(100U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kIsEof)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    EXPECT_CALL(*mockBlk2IoPtr, WriteText(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String p = "some value is written";
    *accessor << p;
}

TEST_F(ReadWriteAccessorImplTest, SyncToFile_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    accessor->m_fileSyncRequired = true;
    auto result = accessor->SyncToFile();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIntegrityCorrupted);
}

TEST_F(ReadWriteAccessorImplTest, SyncToFile_clearRecoverflagfail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_)).Times(2);
    accessor->m_fileSyncRequired = true;
    auto result = accessor->SyncToFile();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, SyncToFile_Success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_)).Times(1);
    accessor->m_fileSyncRequired = true;
    ASSERT_TRUE(accessor->SyncToFile());
}

TEST_F(ReadWriteAccessorImplTest, SyncToFile_streamSyncToFile_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    accessor->m_fileSyncRequired = true;
    ASSERT_FALSE(accessor->SyncToFile());
}

TEST_F(ReadWriteAccessorImplTest, SetFileSize_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->SetFileSize(100);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadWriteAccessorImplTest, SetFileSize_Success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetFileSize(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    ASSERT_TRUE(accessor->SetFileSize(100));
}

TEST_F(ReadWriteAccessorImplTest, PeekChar_nullstreamCheck)
{
    streamNull = true;
    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, PeekChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, PeekChar_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, PeekChar_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadWriteAccessorImplTest, PeekChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadWriteAccessorImplTest, FailedclearRecoveredFlag)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadWriteAccessorImplTest, PeekByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, PeekByte_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, PeekByte_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, PeekByte_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadWriteAccessorImplTest, PeekByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto peekByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, PeekByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(peekByte)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->PeekByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), peekByte);
}

TEST_F(ReadWriteAccessorImplTest, GetChar_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, GetChar_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, GetChar_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(1)
        .WillOnce(Return(ara::core::Result<char>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, GetChar_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadWriteAccessorImplTest, GetChar_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->GetChar();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 'H');
}

TEST_F(ReadWriteAccessorImplTest, GetByte_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, GetByte_fail_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, GetByte_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte())
        .WillOnce(Return(ara::core::Result<ara::core::Byte>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, GetByte_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadWriteAccessorImplTest, GetByte_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto result = accessor->GetByte();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), getByte);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadText();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, ReadText_StreamReadText_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(2)
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')))
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(2)
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')))
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(2)
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')))
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadWriteAccessorImplTest, ReadText_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar())
        .Times(2)
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')))
        .WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testString");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText()).WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadText();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testString");
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadText(6);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_StreamReadText_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_StreamReadText_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(6))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadText(6);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadWriteAccessorImplTest, ReadText_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String testString("testSt");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadText(_)).WillOnce(Return(ara::core::Result<ara::core::String>::FromValue(testString)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadText(6);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), "testSt");
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadBinary();
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_StreamReadBinary_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto getByte = ara::core::Byte(0x3F);
    EXPECT_CALL(*mockBlk2IoPtr, GetByte()).Times(1).WillOnce(Return(ara::core::Result<ara::core::Byte>::FromValue(getByte)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("testBinaryData");
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(4);
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary())
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<bool>::FromValue(false)))
        .WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadBinary();
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadBinary(4);
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_StreamReadBinary_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_StreamReadBinary_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadBinary(4);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadWriteAccessorImplTest, ReadBinary_N_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::String string("test");
    ara::core::Vector<ara::core::Byte> vec(string.begin(), string.end());
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadBinary(_))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromValue(vec)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto res = accessor->ReadBinary(4);
    ASSERT_TRUE(res);
    ASSERT_EQ(res.Value(), vec);
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        accessor->ReadLine('\n');
    } };
    EXPECT_DEATH(operation(), ".*");
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_StreamReadLine_Failure_kValidationFailed)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kValidationFailed)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kValidationFailed);
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_StreamReadLine_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).Times(1).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto result = accessor->ReadLine('\n');
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

TEST_F(ReadWriteAccessorImplTest, ReadLine_recoverCallback)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockFileStateInfoPtr, updateFileStateInfo(_, _, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(2);
    EXPECT_CALL(*mockBlk2IoPtr, ReadLine('\n'))
        .WillOnce(Return(ara::core::Result<ara::core::String>::FromValue("Get line extracted :")));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(true)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag())
        .Times(2)
        .WillOnce(Return(ara::core::Result<void>::FromValue()))
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));

    auto ReadLineResult = accessor->ReadLine('\n');
    std::string strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

TEST_F(ReadWriteAccessorImplTest, GetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_EQ(accessor->GetPosition(), 0);
}

TEST_F(ReadWriteAccessorImplTest, GetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).Times(1).WillOnce(Return(2));
    ASSERT_EQ(accessor->GetPosition(), 2);
}

TEST_F(ReadWriteAccessorImplTest, SetPosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->SetPosition(0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadWriteAccessorImplTest, SetPosition_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetPosition(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->SetPosition(0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, SetPosition_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, SetPosition(_)).Times(1);
    auto result = accessor->SetPosition(0);
    ASSERT_TRUE(result);
}

TEST_F(ReadWriteAccessorImplTest, MovePosition_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kInvalidPosition);
}

TEST_F(ReadWriteAccessorImplTest, MovePosition_fail)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, MovePosition_kBeginning_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_TRUE(result);
}

TEST_F(ReadWriteAccessorImplTest, MovePosition_kEnd_getFileSize_failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

TEST_F(ReadWriteAccessorImplTest, MovePosition_kEnd_MovePosition_failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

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

TEST_F(ReadWriteAccessorImplTest, MovePosition_kEnd_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    auto result = accessor->MovePosition(ara::per::Origin::kEnd, 0);
    ASSERT_TRUE(result);
}

TEST_F(ReadWriteAccessorImplTest, IsEof_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    ASSERT_TRUE(accessor->IsEof());
}

TEST_F(ReadWriteAccessorImplTest, IsEof_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, IsEof()).Times(1).WillOnce(Return(false));
    ASSERT_FALSE(accessor->IsEof());
}

TEST_F(ReadWriteAccessorImplTest, GetSize_nullstreamCheck)
{
    streamNull = true;

    ExpectInitCalls(true, true, true, true, true, true, true, true, false);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_FALSE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_EQ(0, accessor->GetSize());
}

TEST_F(ReadWriteAccessorImplTest, GetSize_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockBlk2IoPtr, GetSize()).WillOnce(Return(100ULL));
    EXPECT_EQ(100ULL, accessor->GetSize());
}

TEST_F(ReadWriteAccessorImplTest, calculateMasterFileSize_append_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Result<uint64_t> result = accessor->calculateMasterFileSize(0U);
    ASSERT_EQ(result.HasValue(), true);
    ASSERT_EQ(result.Value(), 0U);
}

TEST_F(ReadWriteAccessorImplTest, calculateMasterFileSize_addNowPositionError)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Result<uint64_t> result = accessor->calculateMasterFileSize(std::numeric_limits<uint64_t>::max());
    ASSERT_EQ(result.HasValue(), false);
    ASSERT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST_F(ReadWriteAccessorImplTest, calculateMasterFileSize_addEndPositionError)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Result<uint64_t> result = accessor->calculateMasterFileSize(std::numeric_limits<uint64_t>::max());
    ASSERT_EQ(result.HasValue(), false);
    ASSERT_EQ(result.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

TEST_F(ReadWriteAccessorImplTest, calculateMasterFileSize_position_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Result<uint64_t> result = accessor->calculateMasterFileSize(0U);
    ASSERT_EQ(result.HasValue(), true);
    ASSERT_EQ(result.Value(), 2U);
}

TEST_F(ReadWriteAccessorImplTest, calculateMasterFileSize_filesize_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(0));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(2U));
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).Times(3);
    EXPECT_CALL(*mockBlk2IoPtr, GetChar()).Times(1).WillOnce(Return(ara::core::Result<char>::FromValue('H')));
    EXPECT_CALL(*mockBlk2IoPtr, getRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));
    EXPECT_CALL(*mockBlk2IoPtr, MovePosition(_, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0ULL)));
    EXPECT_CALL(*mockBlk2IoPtr, SyncToFileImpl(_));
    EXPECT_CALL(*mockBlk2IoPtr, clearRecoveredFlag());

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    ara::core::Result<uint64_t> result = accessor->calculateMasterFileSize(0U);
    ASSERT_EQ(result.HasValue(), true);
    ASSERT_EQ(result.Value(), 2U);
}

TEST_F(ReadWriteAccessorImplTest, initFileGroupSize_success)
{
    streamNull = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    auto result = accessor->initFileGroupSize();
    ASSERT_TRUE(result);
    ASSERT_EQ(result.Value(), 0U);
}

TEST_F(ReadWriteAccessorImplTest, initFileGroupSize_getOccupiedSizeFailure)
{
    streamNull = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    auto result = accessor->initFileGroupSize();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

TEST_F(ReadWriteAccessorImplTest, initFileGroupSize_getOccupiedSizeSingleObjectFailure)
{
    streamNull = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    auto result = accessor->initFileGroupSize();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kFileNotFound);
}

/// @brief test for reserveStorage reserveStorage fileGroupSize calculate fails
TEST_F(ReadWriteAccessorImplTest, reserveStorage_FileGroupSizeCalculateFailure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->reserveStorage(0U);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief test for reserveStorage reserveStorage deltaSize calculate fails
TEST_F(ReadWriteAccessorImplTest, reserveStorage_DeltaSizeCalculateFailure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(1U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->reserveStorage(0U);
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief test for reserveStorage reserveStorage fails
TEST_F(ReadWriteAccessorImplTest, reserveStorage_reserveStorageReserveFailure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->reserveStorage(0U);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for reserveStorage success
TEST_F(ReadWriteAccessorImplTest, reserveStorage_reserveStorage)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->reserveStorage(0U);
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 0U);
}

/// @brief test for confirmReservedStorage fails
TEST_F(ReadWriteAccessorImplTest, confirmReservedStorage_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->confirmReservedStorage(0U, ara::core::Result<void>::FromError(PerErrc::kExtInternal));
    ASSERT_FALSE(result);
}

/// @brief test for confirmReservedStorage confirm fails
TEST_F(ReadWriteAccessorImplTest, confirmReservedStorage_confirm_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->confirmReservedStorage(0U, ara::core::Result<void>::FromValue());
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test for confirmReservedStorage calculate fails
TEST_F(ReadWriteAccessorImplTest, confirmReservedStorage_confirmResultInvalid)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(-1)));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->confirmReservedStorage(0U, ara::core::Result<void>::FromValue());
    ASSERT_FALSE(result);
}

/// @brief test for confirmReservedStorage calculate fails
TEST_F(ReadWriteAccessorImplTest, confirmReservedStorage_calculate_Failure)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(static_cast<uint64_t>(std::numeric_limits<int64_t>::max()) + 2U));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(std::numeric_limits<int64_t>::max())));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(1U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAppend | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->confirmReservedStorage(1U, ara::core::Result<void>::FromValue());
    ASSERT_FALSE(result);
}

/// @brief test for confirmReservedStorage success
TEST_F(ReadWriteAccessorImplTest, confirmReservedStorage_success)
{
    ExpectInitCalls(true, true, true, true, true, true, true, true, true);
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue()));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .Times(2)
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue()));

    EXPECT_CALL(*mockBlk2IoPtr, GetPosition()).WillOnce(Return(2));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillOnce(Return(0U));

    auto initRes = CallAccessorInit(ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnIn);
    ASSERT_TRUE(initRes);

    auto result = accessor->confirmReservedStorage(0U, ara::core::Result<void>::FromValue());
    ASSERT_TRUE(result);
}

class ReadWriteAccessorAbortTests : public ::testing::Test
{
protected:
    ReadWriteAccessorAbortTests() noexcept : readWriteAccessor {}
    { }

    ~ReadWriteAccessorAbortTests() noexcept override = default;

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

    ReadWriteAccessorImpl readWriteAccessor;
};

/// @brief Verify that SyncToFile() aborts if persistency is not initialized
TEST_F(ReadWriteAccessorAbortTests, SyncToFileAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    readWriteAccessor.m_fileSyncRequired = true;
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readWriteAccessor.SyncToFile();
    } };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SetFileSize() aborts if persistency is not initialized
TEST_F(ReadWriteAccessorAbortTests, SetFileSizeAborts)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the
    // EXPECT_CALL with EXPECT_DEATH, must be executed in lambda otherwise
    // EXPECT_CALL would fail.
    auto operation { [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        readWriteAccessor.SetFileSize(4);
    } };
    EXPECT_DEATH(operation(), ".*");
}

}  // namespace read_write_accessor_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
