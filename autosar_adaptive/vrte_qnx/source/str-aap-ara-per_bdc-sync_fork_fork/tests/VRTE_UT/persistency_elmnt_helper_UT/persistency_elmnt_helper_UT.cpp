/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/persistency/mock_persistency_container.h"
#include "tests/mocks/persistency/mock_persistency_storage_info.h"
#include "tests/mocks/update_and_install/mock_backupFileInfo.h"
#include "tests/mocks/utils/mock_ccrc_factory.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_posix_filehandler.h"
#include "utils/persistency_elmnt_helper.h"

#include "ara/per/per_error_domain.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <utility>

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::per::PerErrc;
using utils::FileSystemHelper;
using utils::PerElementHelper;

MockCrc* mockCrcRawPtr;
std::shared_ptr<CICrc> mockCrc;

class PerElementHelper_UT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockBackupInfoPtr = new MockBackupInfo();
        mockPersistencyContainerPtr = new MockPersistencyContainer();
        mockPersistencyStorageInfoPtr = new MockPersistencyStorageInfo();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingChecksumPtr = std::make_unique<MockConfigRedundancyHandlingChecksum>();
        mockPosixFileHandlerPtr = new MockPosixFileHandler();
        mockCCrcFactoryPtr = new MockCCrcFactory();
        mockCrc = std::make_shared<MockCrc>();
        mockCrcRawPtr = dynamic_cast<MockCrc*>(mockCrc.get());
    }

    static void
    TearDownTestSuite()
    {
        delete mockFileSystemHelperPtr;
        mockFileSystemHelperPtr = nullptr;

        delete mockBackupInfoPtr;
        mockBackupInfoPtr = nullptr;

        delete mockPersistencyContainerPtr;
        mockPersistencyContainerPtr = nullptr;

        delete mockPersistencyStorageInfoPtr;
        mockPersistencyStorageInfoPtr = nullptr;

        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingChecksumPtr.reset();

        delete mockPosixFileHandlerPtr;

        delete mockCCrcFactoryPtr;
        mockCCrcFactoryPtr = nullptr;

        mockCrc.reset();
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockBackupInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyContainerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyStorageInfoPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingChecksumPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPosixFileHandlerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCCrcFactoryPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCrc.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCrcRawPtr));
    }

    static const utils::pmr::String m_test_path;
};

const utils::pmr::String PerElementHelper_UT::m_test_path = "test/PerElmnt";
ara::core::StringView portShortName = "dummy";

///////////// setup
namespace pers_elmn_ut
{

/// @brief Unit Tests of the Persistency Element Helper class implementation
///
/// @page PersElmnUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersKeyV_UT
///      :id: TS_UT_PERSELMN
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Element Helper Framework implementation together with its
///  functions are tested.
///
///
/// @endverbatim
/// @}

TEST_F(PerElementHelper_UT, setupRootDirFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, false));
}

/// @brief call setup() and underlying file system helper returns 'false'
/// expected result: false
TEST_F(PerElementHelper_UT, setupMasterFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, false));
}

TEST_F(PerElementHelper_UT, setupMoNFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 1, false));
}

TEST_F(PerElementHelper_UT, setupCrcFileCreateFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::setup(m_test_path, 0, true));
}

TEST_F(PerElementHelper_UT, setupSuccess)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_TRUE(PerElementHelper::setup(m_test_path, 1, true));
}

///////////// remove

TEST_F(PerElementHelper_UT, removeFails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(false));
    EXPECT_FALSE(PerElementHelper::remove(m_test_path));
}

TEST_F(PerElementHelper_UT, removeSuccess)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillOnce(Return(true));
    EXPECT_TRUE(PerElementHelper::remove(m_test_path));
}

///////////// verify

TEST_F(PerElementHelper_UT, verifyMasterIsDirFails)
{
    unsigned int cfgM = 0;
    unsigned int cfgN = 0;
    bool cfgCrc = false;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyCrcNotExistFails)
{
    unsigned int cfgM = 0;
    unsigned int cfgN = 0;
    bool cfgCrc = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyNoMinimumRedundantCopiesFails)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;

    InSequence seq;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(4)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(3)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_FALSE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyMinimumRedundantCopiesSuccess)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;

    InSequence seq;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(3)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(4)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_TRUE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifyNoRedundancySuccess)
{
    unsigned int cfgM = 0;
    unsigned int cfgN = 0;
    bool cfgCrc = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_TRUE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

TEST_F(PerElementHelper_UT, verifySuccess)
{
    unsigned int cfgM = 3;
    unsigned int cfgN = 5;
    bool cfgCrc = true;
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(7)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_TRUE(PerElementHelper::verify(m_test_path, cfgM, cfgN, cfgCrc));
}

/// @brief getStorageUserDataPath success
TEST_F(PerElementHelper_UT, getStorageUserDataPathTest)
{
    auto result = utils::PerElementHelper::getStorageUserDataPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/user_data");
}

/// @brief getStorageWorkTransactionPath success
TEST_F(PerElementHelper_UT, getStorageWorkTransactionPathTest)
{
    auto result = utils::PerElementHelper::getStorageWorkTransactionPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/work_transaction");
}

/// @brief getStorageBackupDirPath success
TEST_F(PerElementHelper_UT, getStorageBackupDirPathTest)
{
    auto result = utils::PerElementHelper::getStorageBackupDirPath("/storage/file");
    EXPECT_EQ(result, "/storage/file/backup");
}

/////////////////////////////////////// setupFromInitFile ///////////////////////////////////////

/// @brief setupFromInitFile createRecursive fails
TEST_F(PerElementHelper_UT, setupFromInitFile_createRecursive_fail)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(false));

    auto result = utils::PerElementHelper::setupFromInitFile("dummyFile", "dummyInit", 0U, ara::core::nullopt);
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile master file copyRecursive fails
TEST_F(PerElementHelper_UT, setupFromInitFile_copyRecursive_fail)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(false));

    auto result = utils::PerElementHelper::setupFromInitFile("dummyFile", "dummyInit", 0U, ara::core::nullopt);
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile without crc or redundancy - success
TEST_F(PerElementHelper_UT, setupFromInitFile_noRedundancyOrCrc_success)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true));

    auto result = utils::PerElementHelper::setupFromInitFile("dummyFile", "dummyInit", 0U, ara::core::nullopt);
    EXPECT_TRUE(result);
}

/// @brief setupFromInitFile with three redundant copies but no CRC - copyRecursive for redundant copy fails
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesNoCrc_copyRecursive_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).WillOnce(Return(true)).WillOnce(Return(false));

    auto result = utils::PerElementHelper::setupFromInitFile("dummyFile", "dummyInit", 3U, ara::core::nullopt);
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies but no CRC - success
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesNoCrc_success)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));

    auto result = utils::PerElementHelper::setupFromInitFile("dummyFile", "dummyInit", 3U, ara::core::nullopt);
    EXPECT_TRUE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - crcConfig has no value
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_crcConfig_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(ara::core::nullopt));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - crcFactory->create() fails
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_create_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal)));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - posixFileHandler->Read() fails
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_posixFileHandlerRead_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - crc->calc()
/// fails
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_crcCalc_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(10U)));
    EXPECT_CALL(*mockCrcRawPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - posixFileHandler->Write() fails
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_posixFileHandlerWrite_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(10U)))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mockCrcRawPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - write failed with fewer bytes written
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_wroteFewerBytes_fails)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(10U)))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mockCrcRawPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(4U)));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_FALSE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC - success
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_success)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(10U)))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mockCrcRawPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(8U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_TRUE(result);
}

/// @brief setupFromInitFile with three redundant copies and CRC, empty read from file - success
TEST_F(PerElementHelper_UT, setupFromInitFile_threeRedundantCopiesAndCrc_emptyRead_success)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, copyRecursive(_, _)).Times(4).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
    EXPECT_CALL(*mockCCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mockCrc)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto result = utils::PerElementHelper::setupFromInitFile(
        "dummyFile", "dummyInit", 3U, config::RedundancyHandling(utils::mocked));
    EXPECT_TRUE(result);
}

}  // namespace pers_elmn_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
