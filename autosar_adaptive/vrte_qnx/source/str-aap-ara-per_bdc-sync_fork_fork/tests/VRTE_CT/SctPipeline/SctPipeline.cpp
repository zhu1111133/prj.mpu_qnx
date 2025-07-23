/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "pipeline/pipe_factory.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/utils/mock_ccrc_factory.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_posix_filehandler.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "ara/core/pmr/safe_memory_resource.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <glob.h>

#include <type_traits>

/// @brief Mock for POSIX APIs
///
/// Some of the pipeline functions share names with POSIX APIs, so we can't use posix_mock. Instead, we have to mock the
/// APIs individually here.
class MockPosixApi
{
public:
    MOCK_METHOD(int, Stat, (const char*, struct stat*));
    MOCK_METHOD(int, Glob, (const char*, int, int (*)(const char*, int), glob_t*));
    MOCK_METHOD(void, Globfree, (glob_t*));
};

std::unique_ptr<MockPosixApi> mockPosixApi;

// Mock and unmock POSIX APIs.
// clang-format off
#define stat(x, y) mockPosixApi->Stat((x), (y))
#define glob mockPosixApi->Glob
#define globfree mockPosixApi->Globfree
#include "pipeline/blockdriver.cpp"
#undef stat
#undef glob
#undef globfree
// clang-format on

using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArgPointee;

using utils::ExtnOpenMode;

class SctPipeline : public ::testing::Test
{
public:
    std::shared_ptr<MockCrc> mockCrcPtr;
    config::RedundancyHandling mockedRedundancyHandling { utils::mocked };
    const char* globPaths[1] = { "master" };
    ara::core::pmr::polymorphic_allocator<void> allocator;

protected:
    void
    SetUp()
    {
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };

        mockCrcPtr = std::make_shared<MockCrc>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
        mockConfigRedundancyHandlingChecksumPtr = std::make_unique<MockConfigRedundancyHandlingChecksum>();
        mockPosixApi = std::make_unique<MockPosixApi>();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPosixFileHandlerPtr = new MockPosixFileHandler();
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
    }

    void
    TearDown() override
    {

        testing::Mock::VerifyAndClearExpectations(mockCrcPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingChecksumPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockPosixApi.get());
        testing::Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        testing::Mock::VerifyAndClearExpectations(mockPosixFileHandlerPtr);
        testing::Mock::VerifyAndClearExpectations(mockWorkTransactionPtr);
        testing::Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);

        mockCrcPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        mockConfigRedundancyHandlingChecksumPtr.reset();
        mockPosixApi.reset();
        delete mockPerElementHelperPtr;
        delete mockPosixFileHandlerPtr;
        delete mockWorkTransactionPtr;
        delete mockFileSystemHelperPtr;
    }

    void
    createValidFsPipe(std::unique_ptr<pipeline::CBlk2Io>& fsPipe)
    {
        // Mocks for Redundancy::parseConfig()
        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandlings())
            .WillOnce(Return(Span<const config::RedundancyHandling>({ mockedRedundancyHandling })));
        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillOnce(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillOnce(Return(ara::core::nullopt));

        EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
        EXPECT_CALL(*mockPosixApi, Stat(_, _))
            .Times(2)
            // stat for master
            .WillOnce(DoAll(SetArgPointee<1>((struct stat) { .st_mode = S_IFREG }), Return(0)))
            // stat for crc
            .WillOnce(Return(-1));
        EXPECT_CALL(*mockPosixApi, Glob(_, _, _, _))
            .WillOnce(DoAll(
                // glob finds only the master file
                SetArgPointee<3>(
                    (glob_t) { .gl_pathc = sizeof(globPaths) / sizeof(char*), .gl_pathv = (char**)(globPaths) }),
                Return(0)));
        EXPECT_CALL(*mockPosixApi, Globfree(_)).WillOnce(Return());

        // Create a valid FileStorage pipe
        ExtnOpenMode openMode = (ExtnOpenMode::kAtTheBeginning | ExtnOpenMode::kExtnOut);
        fsPipe = pipeline::PipeFactory::createFsPipe(
            "/dummyPath/user_data/", openMode, config::FileStorage(utils::mocked), allocator);
        return;
    }

    void
    createValidKvsPipe(std::unique_ptr<pipeline::CIPipe>& kvsPipe)
    {
        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
            .WillOnce(Return(utils::pmr::String("dummyUri/user_data")));
        StringView dummyUri { "dummyUri" };
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris())
            .WillOnce(Return(Span<const ara::core::StringView>(&dummyUri, 1)));

        // Mocks for Redundancy::parseConfig()
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandlings())
            .WillOnce(Return(Span<const config::RedundancyHandling>({ mockedRedundancyHandling })));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillOnce(Return(ara::core::nullopt));
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillOnce(Return(ara::core::nullopt));

        // Create a valid KeyValueStorage pipe
        kvsPipe = pipeline::PipeFactory::createKvsPipe(config::KeyValueStorage(utils::mocked), allocator);
        return;
    }
};

// Scenario 1: Call pipeline::PipeFactory::createKvsPipe() with a valid configuration to construct a KeyValueStorage pipeline
TEST_F(SctPipeline, S1_CreateKvsPipe)
{
    // Create a valid KeyValueStorage pipe
    std::unique_ptr<pipeline::CIPipe> kvsPipe;
    createValidKvsPipe(kvsPipe);
    ASSERT_TRUE(kvsPipe);
}

// Scenario 2: Call pipeline::PipeFactory::createFsPipe() with a valid configuration to construct a FileStorage pipeline
TEST_F(SctPipeline, S2_CreateFsPipe)
{
    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);
}

// Scenario 3: Call pipeline::CBlk2Io::WriteBinary() with zero bytes
TEST_F(SctPipeline, S3_CallWriteBinaryWithZeroBytes)
{
    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);

    // Explicitly check that none of the variants of pipeline::PosixFileHandler::Write() were called
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const char>>())).Times(0);
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>())).Times(0);

    // Call pipeline::CBlk2Io::WriteBinary() with zero bytes
    auto res = fsPipe->WriteBinary(ara::core::Span<const ara::core::Byte> {});
    ASSERT_TRUE(res);
}

// Scenario 4: Verify modular access to underlying OS
TEST_F(SctPipeline, S4_VerifyModularAccessToUnderlyingOs)
{
    // Verify that the base class of pipeline::PosixFileHandler is abstract
    ASSERT_TRUE((std::is_base_of<utils::IFileHandler, utils::PosixFileHandler>::value));
    ASSERT_TRUE(std::is_abstract<utils::IFileHandler>());

    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);

    // Call pipeline::CBlk2Io::ReadText()
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _)).WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue()));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Read(An<ara::core::Span<uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue(5)));
    auto readRes = fsPipe->ReadText();
    ASSERT_TRUE(readRes);
}

// Scenario 5: Write text to the internal buffer and sync to the underlying filesystem
TEST_F(SctPipeline, S5_WriteToInternalBufferAndSync)
{
    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);

    // Write text to the internal buffer
    ara::core::String stringToWrite = "abcdefg";
    auto writeRes = fsPipe->WriteText(stringToWrite);
    ASSERT_TRUE(writeRes);

    // Sync the internal buffer to the underlying filesystem
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _)).WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue()));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue()));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).Times(2).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));
    auto syncRes = fsPipe->SyncToFile();
    ASSERT_TRUE(syncRes);
}

// Scenario 6: Write a block's worth of text content, then write one more character to the internal buffer, causing a write to the filesystem
TEST_F(SctPipeline, S6_WriteToInternalBufferCausingWriteToFilesystem)
{
    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);

    // Write a block's worth of text to the internal buffer
    ara::core::String stringToWrite1;
    stringToWrite1.append(static_cast<size_t>(4096), 'x');
    auto writeRes = fsPipe->WriteText(stringToWrite1);
    ASSERT_TRUE(writeRes);

    // Write one more character to the buffer, causing the buffer to overflow, triggering a write to the filesystem
    ara::core::String stringToWrite2 = "1";
    EXPECT_CALL(*mockPosixFileHandlerPtr, Seek(_, _)).WillOnce(Return(ara::core::Result<std::uint64_t>::FromValue()));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>()))
        .WillOnce(Return(ara::core::Result<std::uint32_t>::FromValue()));
    EXPECT_CALL(*mockPosixFileHandlerPtr, Flush()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    writeRes = fsPipe->WriteText(stringToWrite2);
    ASSERT_TRUE(writeRes);
}

// Scenario 7: Call pipeline::CBlk2Io::GetSize() before and after writing data to the buffer
TEST_F(SctPipeline, S7)
{
    // Create a valid FileStorage pipe
    std::unique_ptr<pipeline::CBlk2Io> fsPipe;
    createValidFsPipe(fsPipe);
    ASSERT_TRUE(fsPipe);

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(0)));

    // Ensure that no write to the filesystem is performed
    EXPECT_CALL(*mockPosixFileHandlerPtr, Write(An<ara::core::Span<const uint8_t>>())).Times(0);

    // Call GetSize() before writing data to the buffer
    uint64_t firstSize = fsPipe->GetSize();
    ASSERT_EQ(firstSize, 0);

    // Write data to the buffer
    ASSERT_TRUE(fsPipe->WriteText("0123456789"));

    // Call GetSize() to verify that the data in the buffer is included in the size
    uint64_t secondSize = fsPipe->GetSize();
    uint64_t expectedSize = firstSize + 10;
    EXPECT_EQ(secondSize, expectedSize);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
