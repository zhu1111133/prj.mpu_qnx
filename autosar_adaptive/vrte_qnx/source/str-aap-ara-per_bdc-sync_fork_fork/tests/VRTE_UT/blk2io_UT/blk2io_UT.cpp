/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/stream_buffer.h"
#include "tests/mocks/pipeline/mock_driver.h"
#include "tests/mocks/pipeline/mock_pipe.h"
#include "tests/mocks/utils/mock_file_system_helper.h"

#include "tests/mocks/mock_logging.h"

// this MUST be included after the real stream_buffer header
#include "tests/mocks/pipeline/mock_streambuffer.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <ctime>
#include <sstream>

#define private public
#include "pipeline/blk2io.cpp"
#undef private
#undef cstreambuffer

using pipeline::CBlk2Io;
using pipeline::CIDriver;
using pipeline::CIPipe;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

class cblk2io_UT : public testing::Test
{
public:
    std::shared_ptr<CIDriver> m_mockDriver;
    std::unique_ptr<CIPipe> m_mockPipe;

    const uint32_t testBlockSize = 1;

    MockCIPipe* m_rawMockPipe;
    MockCDriver* m_rawMockDriver;

    ara::core::pmr::polymorphic_allocator<void> allocator;

    static void
    SetUpTestSuite()
    {
        mockStreamBufferPtr = new MockStreamBuffer(nullptr);
        mockFileSystemHelperPtr = new MockFileSystemHelper();
    }

    static void
    TearDownTestSuite()
    {
        delete mockStreamBufferPtr;
        delete mockFileSystemHelperPtr;
    }

    void
    SetUp() override
    {
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };

        m_mockPipe = std::make_unique<MockCIPipe>();
        std::srand(static_cast<uint32_t>(std::time(nullptr)));
        m_cblk2io = std::make_unique<CBlk2Io>(
            ara::core::StringView("dummy"), utils::ExtnOpenMode::kAtTheBeginning, allocator);

        m_rawMockPipe = dynamic_cast<MockCIPipe*>(m_mockPipe.get());

        m_mockDriver = std::make_shared<MockCDriver>();
        m_rawMockDriver = dynamic_cast<MockCDriver*>(m_mockDriver.get());
    }

    void
    TearDown() override
    {
        m_cblk2io.reset();
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(m_rawMockPipe));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockStreamBufferPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
    }

    static void
    fill_rand(char* buffer, int size)
    {
        for (auto i = 0; i < size; ++i)
        {
            buffer[i] = static_cast<char>(rand());
        }
    }

    std::unique_ptr<CBlk2Io> m_cblk2io;
};

namespace blk2io_ut
{

/// @brief Unit tests for blk2io
///
/// @page Blk2IOUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Blk2IO_UT
///      :id: TS_UT_BLK2IO
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  blk2io implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

// Pipe function seems not to be implemented, so no tests done until implementation is finished !!!

/// @brief create and destroy CBlk2Io without data
///
/// **Test Results**: no exception
TEST_F(cblk2io_UT, CreateAndDestroyEmpty)
{
    // nothing to do here, "SetUp" and "TearDown" do the job
}

/// @brief create and destroy CBlk2Io with data
///
/// **Test Results**: no exception
TEST_F(cblk2io_UT, CreateAndDestroyIoStreamBufferSet)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
}

/// @brief get data from eof stream
///
/// **Test Results**: end of file
TEST_F(cblk2io_UT, GetCharEof)
{
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kIsEof);
}

/// @brief get data from eof stream
///
/// **Test Results**: end of file
TEST_F(cblk2io_UT, GetCharBad)
{
    m_cblk2io->myStream->setstate(std::ios::badbit);
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief get data from nullptr stream
///
/// **Test Results**: end of file
TEST_F(cblk2io_UT, GetCharNullPtr)
{
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kExtInternal);
}

/// @brief get data from empty stream
///
/// **Test Results**: end of file
TEST_F(cblk2io_UT, GetCharEmptyStream)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "";
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief read
///
/// **Test Result**: always error
TEST_F(cblk2io_UT, read)
{
    auto result = m_cblk2io->read(nullptr, 0, CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief recover
///
/// **Test Result**: always error
TEST_F(cblk2io_UT, recover)
{
    auto result = m_cblk2io->recover(nullptr, 0);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info connectDriver
///
/// **Test Result**: Driver was sucessfully connected
TEST_F(cblk2io_UT, connectDriver)
{
    auto connectResult = m_cblk2io->connectDriver(m_mockDriver);
    EXPECT_EQ(connectResult.Error(), PerErrc::kExtInternal);
}

/// @brief get info of SetPosition with nullptr
///
/// **Test Result**: Read returns kExtInternal error
TEST_F(cblk2io_UT, SetPosition_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    auto readResult = m_cblk2io->SetPosition(0U);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief set position when EOF bit is set
///
/// **Test Result**: SetPosition returns positive result
TEST_F(cblk2io_UT, SetPosition_EOF)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    // Fail bit is set along with eof bit, when the eof was reached during read operation
    m_cblk2io->myStream->setstate(std::ios::failbit);
    auto result = m_cblk2io->SetPosition(0U);
    ASSERT_TRUE(result);
}

/// @brief get info of MovePosition with nullptr
///
/// **Test Result**: Read returns kExtInternal error
TEST_F(cblk2io_UT, MovePosition_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    auto readResult = m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 0U);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief Call MovePosition with an incorrect Origin
///
/// **Test Result**: returns error
TEST_F(cblk2io_UT, MovePosition_IncorrectOrigin)
{
    m_cblk2io->myStream = nullptr;
    auto readResult = m_cblk2io->MovePosition(static_cast<ara::per::Origin>(999), 0U);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief move position when EOF bit is set
///
/// **Test Result**: MovePosition returns positive result
TEST_F(cblk2io_UT, MovePosition_EOF)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    // Fail bit is set along with eof bit, when the eof was reached during read operation
    m_cblk2io->myStream->setstate(std::ios::failbit);

    auto result = m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 0U);
    ASSERT_TRUE(result);
}

/// @brief get info of ReadText reading a empty file
///
/// **Test Result**: ReadText returns kIsEof error
TEST_F(cblk2io_UT, ReadText_EmptyFile)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "";
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief get info of ReadText nullptr
///
/// **Test Result**: ReadText returns kExtInternal error
TEST_F(cblk2io_UT, ReadText_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief get info of ReadText reading a single line
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_singleLine)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));

    auto readResult = m_cblk2io->ReadText();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    ASSERT_EQ(readResult.Value(), "abc def");
    // check IsEof is reached after ReadText

    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief get info of ReadText reading a multiple line
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_multipleLine)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc\ndef";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadText();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc\ndef");
    // check IsEof is reached after ReadText
    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief ReadText_Eof_ErrorTest
///
/// **Test Result**: ReadText returns kIsEof when file is at the end
TEST_F(cblk2io_UT, ReadText_Eof_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadText();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc def");
    // check IsEof is reached after ReadText
    ASSERT_TRUE(m_cblk2io->IsEof());

    // call ReadText again after file has already reached IsEof
    readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief ReadText_FilestreamFail_ErrorTest
///
/// **Test Result**: ReadText returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadText_FilestreamFail_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadText again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief ReadText n on a empty file
///
/// **Test Result**: ReadText_n returns kIsEof error
TEST_F(cblk2io_UT, ReadText_N_EmptyFile)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "";
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText(4);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief get info of ReadText(n) nullptr
///
/// **Test Result**: ReadText(n) returns kExtInternal error
TEST_F(cblk2io_UT, ReadText_N_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText(1);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief get info of ReadText reading n char
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_data)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(5);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc d");
}

/// @brief get info of ReadText reading n char
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_over128_data)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc "
                                  "def g9abc def "
                                  "g10abc def 11abc def 12abc def 13";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(130);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(),
              "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
              "g10abc def 11abc def 12abc def 1");
}

/// @brief get info of ReadText reading n char
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_just128_data)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc "
                                  "def g9abc def "
                                  "g10abc def 11abc def 12abc def 13";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(128);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(),
              "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
              "g10abc def 11abc def 12abc def");
}

/// @brief get info of ReadText reading n char exceeding IsEof
///
/// **Test Result**: ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_data_EXCEEDING_FILE)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadText(10);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc def");

    readResult = m_cblk2io->ReadText(2);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief ReadText_N_FilestreamFail_ErrorTest
///
/// **Test Result**: ReadText returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadText_N_FilestreamFail_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadText again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadText(3);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief RecoverData_data
///
/// **Test Result**: RecoverData returns the recovered data
TEST_F(cblk2io_UT, RecoverData_data)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // RecoverData return the recovered block

    auto readResult = m_cblk2io->RecoverData();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc def");
}

/// @brief get info of ReadBinary reading a single line
///
/// **Test Result**: ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_singleLine)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    // check IsEof is reached after ReadBinary
    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief get info of ReadBinary reading a multiple line
///
/// **Test Result**: ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_multipleLine)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc\ndef";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    // check IsEof is reached after ReadBinary
    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief ReadBinary_Eof_ErrorTest
///
/// **Test Result**: ReadBinary returns kIsEof when file is at the end
TEST_F(cblk2io_UT, ReadBinary_Eof_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    // check IsEof is reached after ReadBinary
    ASSERT_TRUE(m_cblk2io->IsEof());

    // call ReadBinary again after file has already reached IsEof
    readResult = m_cblk2io->ReadBinary();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief ReadBinary_FilestreamFail_ErrorTest
///
/// **Test Result**: ReadBinary returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadBinary_FilestreamFail_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadBinary again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief get info of ReadBinary reading n Bytes
///
/// **Test Result**: ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_N_data)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    auto readResult = m_cblk2io->ReadBinary(3);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
}

/// @brief get info of ReadBinary reading n char exceeding IsEof
///
/// **Test Result**: ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_N_data_EXCEEDING_FILE)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary(10);
    ASSERT_TRUE(readResult) << readResult.Error().Message();

    readResult = m_cblk2io->ReadBinary(2);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief ReadBinary_N_FilestreamFail_ErrorTest
///
/// **Test Result**: ReadBinary returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadBinary_N_FilestreamFail_ErrorTest)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadBinary again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadBinary(3);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief get info of Write
///
/// **Test Result**: result equals to internal error
TEST_F(cblk2io_UT, Write)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto writeResult = m_cblk2io->write(block, blockId, testBlockSize, CheckValidity::ENABLE);
    ASSERT_FALSE(writeResult);
    EXPECT_EQ(writeResult.Error(), PerErrc::kExtInternal);
}

/// @brief get info ioctl for sync
///
/// **Test Result**: assert false
TEST_F(cblk2io_UT, ioctl_sync)
{
    auto result = m_cblk2io->ioctl(PipeIoctl::SYNC);
    ASSERT_FALSE(result);
}

/// @brief get info ioctl for reset
///
/// **Test Result**: Assert false
TEST_F(cblk2io_UT, ioctl_reset)
{
    EXPECT_CALL(*mockStreamBufferPtr, mreset());
    auto result = m_cblk2io->ioctl(PipeIoctl::RESET);
    ASSERT_FALSE(result);
}

/// @brief get info of connectPipe and ioctl
///
/// **Test Result**: Assert true
TEST_F(cblk2io_UT, ioctl_next)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);

    EXPECT_CALL(*m_rawMockPipe, ioctl(_, _)).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    auto ioctlResult = m_cblk2io->ioctl(PipeIoctl::SYNC);
    ASSERT_TRUE(ioctlResult);
}

/// @brief get info PipeReadFwd
///
/// **Test Result**: result equals to internal error
TEST_F(cblk2io_UT, PipeReadFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->PipeReadFwd(block, blockId);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and PipeReadFwd
///
/// **Test Result**: read value shall be displayed
TEST_F(cblk2io_UT, connectPipeReadFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, read(_, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(4294967295U)));
    auto readFwdResult = m_cblk2io->PipeReadFwd(block, blockId);
    EXPECT_EQ(readFwdResult.Value(), 4294967295);
}

/// @brief get info of connectPipe and PipeReadFwd
///
/// **Test Result**: read value shall be displayed
TEST_F(cblk2io_UT, PipeReadFwdWithRecoveryEnabled)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    m_cblk2io->m_recovery = true;

    EXPECT_CALL(*m_rawMockPipe, recover(_, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(123456U)));
    auto readFwdResult = m_cblk2io->PipeReadFwd(block, blockId);
    EXPECT_EQ(readFwdResult.Value(), 123456U);
}

/// @brief get info PipeWriteFwd
///
/// **Test Result**: result equals to internal error
TEST_F(cblk2io_UT, PipeWriteFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->PipeWriteFwd(block, blockId, testBlockSize);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and PipeWriteFwd
///
/// **Test Result**: write value shall be displayed
TEST_F(cblk2io_UT, connectPipeWriteFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    const uint32_t testDataSize = 2147483647;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, write(_, _, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testDataSize)));
    auto writeFwdResult = m_cblk2io->PipeWriteFwd(block, blockId, testDataSize);
    EXPECT_EQ(writeFwdResult.Value(), testDataSize);
}

/// @brief get info PipeIoctlFwd with reset
///
/// **Test Result**: Assert false
TEST_F(cblk2io_UT, PipeIoctlFwd_Reset)
{
    EXPECT_CALL(*mockStreamBufferPtr, mreset());
    auto result = m_cblk2io->PipeIoctlFwd(PipeIoctl::RESET);
    ASSERT_FALSE(result);
}

/// @brief get info PipeIoctlFwd with sync
///
/// **Test Result**: Assert false
TEST_F(cblk2io_UT, PipeIoctlFwd_Sync)
{
    auto result = m_cblk2io->PipeIoctlFwd(PipeIoctl::SYNC);
    ASSERT_FALSE(result);
}

/// @brief get info of connectPipe and PipeIoctlFwd
///
/// **Test Result**: Assert True
TEST_F(cblk2io_UT, connectPipeIoctlFwd)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);

    EXPECT_CALL(*m_rawMockPipe, ioctl(_, _)).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    auto ioctlResult = m_cblk2io->PipeIoctlFwd(PipeIoctl::SYNC);
    ASSERT_TRUE(ioctlResult);
}

/// @brief get info of seek_p
///
/// **Test Result**: result equals to internal error
TEST_F(cblk2io_UT, seek_p)
{
    uint32_t blockId = 0;
    auto result = m_cblk2io->seek_p(blockId);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of tell_p
///
/// **Test Result**: result equals to internal error
TEST_F(cblk2io_UT, tell_p)
{
    auto result = m_cblk2io->tell_p();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe
///
/// **Test Result**: Assert true
TEST_F(cblk2io_UT, connectPipe)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result) << "connect pipe failed";
}

/// @brief get data from end of a stream
///
/// **Test Result**: end of file
TEST_F(cblk2io_UT, getStreamAtEnd)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(1u);
    char buffer[4096U];
    memset(buffer, 'a', sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief get data from a stream
///
/// **Test Result**: correct data
TEST_F(cblk2io_UT, GetCharSuccess)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(1u);
    char buffer[4096U];
    memset(buffer, 'a', sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_TRUE(m_cblk2io->SetPosition(0));
    auto getResult = m_cblk2io->GetChar();
    ASSERT_TRUE(getResult);
    EXPECT_EQ(getResult.Value(), 'a');
}

/// @brief write to stream
///
/// **Test Result**: correct number of bytes written
TEST_F(cblk2io_UT, WriteText)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream.reset(string_ptr);

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(sizeof(buffer), m_cblk2io->GetPosition());
}

/// @brief write to stream with kAppend
///
/// **Test Result**: correct number of bytes written
TEST_F(cblk2io_UT, WriteTextAppend)
{
    auto string_ptr = new std::stringstream;

    // Create a new test object to use kAppend
    auto testObj = std::make_unique<CBlk2Io>(ara::core::StringView("dummy"), utils::ExtnOpenMode::kAppend, allocator);
    testObj->myStream.reset(string_ptr);

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(testObj->WriteText(stringToWrite));
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(sizeof(buffer), testObj->GetPosition());
}

/// @brief write withNullptr
///
/// **Test Result**: kNotInitialised returned
TEST_F(cblk2io_UT, WriteText_Nullptr)
{
    m_cblk2io->myStream = nullptr;

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;
    auto getRes = m_cblk2io->WriteText(stringToWrite);
    ASSERT_FALSE(getRes);
    EXPECT_EQ(getRes.Error(), PerErrc::kExtInternal);
}

/// @brief Unit Test to check WriteBinary method of cblk2io class is successful if the input argument is valid
TEST_F(cblk2io_UT, WriteBinary)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream.reset(string_ptr);

    ara::core::Byte buffer[4096U];
    std::memset(buffer, '1', 4096);

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(buffer, sizeof(buffer))));
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(sizeof(buffer), m_cblk2io->GetPosition());
}

/// @brief Unit Test to check WriteBinary method of cblk2io class is failing if the span<byte> to be written to file is zero in
/// size
TEST_F(cblk2io_UT, WriteBinary_size_zero_bytes)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    ara::core::Byte buffer[0];

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(buffer, sizeof(buffer))));
}

/// @brief Unit Test to check WriteBinary method of cblk2io class to sanitize if the span<byte> points to a nullptr
TEST_F(cblk2io_UT, WriteBinary_span_nullptr_size_greater_than_zero)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    EXPECT_FALSE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(nullptr, std::size_t(10))));
}

/// @brief Unit Test to check WriteBinary method of cblk2io class to sanitize if the span<byte> points to a nullptr and size
/// zero
TEST_F(cblk2io_UT, WriteBinary_span_nullptr_size_zero)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(nullptr, std::size_t(0))));
}

/// @brief write string to stream
///
/// **Test Result**: correct number of bytes written
TEST_F(cblk2io_UT, WriteString)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream.reset(string_ptr);

    const char buffer[] = "teststring";
    ara::core::StringView str_view(buffer);

    EXPECT_NO_THROW(*m_cblk2io << str_view);
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(strlen(buffer), m_cblk2io->GetPosition());
}

/// @brief This Test is to verify the ReadLine() API that it reads the complete line of characters into a
/// String.advancing the current position accordingly
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: write a line-"Get line extracted :\n" to stringstream via cblk2io::WriteText() and read back this
/// line from it via ReadLine().
///
/// **Test Result**:ReadLine() reads the line "Get line extracted :\n" successfully
TEST_F(cblk2io_UT, ReadLine)
{
    // create the stringstream object
    // assign the iostream pointer(myStream) to stringstream
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream.reset(string_ptr);
    m_cblk2io->m_nextPipeError.EmplaceValue(1u);
    const char buffer[] = "Get line extracted :\n";
    // prepare the string to be written in stringstream and write via WriteText() API
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    // after writing the data to stringstream,compare it with the written data via mem copy
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    // set the postion to the beginning of the stream buffer
    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // read the line via API ReadLine() and compare it with the predefined string which is bascically a written data to
    // stringstream
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    ara::core::String strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

/// @brief This Test is to verify the ReadLine() API.
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// ****Test Scenario****: read the line from empty stringstream via ReadLine().
/// **Test Result**:ReadLine() returns error
TEST_F(cblk2io_UT, ReadLine_ReadEmptyFile)
{
    // create the stringstream object
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    // read the line via API ReadLine() and check it is returning a error as the stream is empty

    EXPECT_FALSE(m_cblk2io->ReadLine('\n'));
}

/// @brief This Test is to verify the ReadLine() API.
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine().
///
/// **Test Result**:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_ReadUntilEof)
{
    // create the stringstream object
    // assign the iostream pointer(myStream) to stringstream
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream.reset(string_ptr);
    m_cblk2io->m_nextPipeError.EmplaceValue(1u);
    const char buffer[] = "Get line extracted :";
    // prepare the string to be written in stringstream and write via WriteText() API
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    // after writing the data to stringstream,compare it with the written data via mem copy
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    // set the postion to the beginning of the stream buffer
    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // read the line via API ReadLine() and compare it with the predefined string which is bascically a written data to
    // stringstream
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    ASSERT_TRUE(ReadLineResult);
    ara::core::String strTocmpr("Get line extracted :");
    EXPECT_STREQ(ReadLineResult.Value().c_str(), strTocmpr.c_str());
}

/// @brief This Test is to verify the ReadLine() API
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine().
///
/// **Test Result**:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_PhysicalStorageError)
{
    // create the stringstream object
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // set the bad bit
    m_cblk2io->myStream->setstate(std::ios_base::badbit);
    // read the line via API ReadLine() and check ReadLine() returns kPhysicalStorageFailure
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief This Test is to verify the ReadLine() API
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine().
///
/// **Test Result**:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_InternalError)
{
    // create the stringstream object
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // set the fail bit
    std::stringstream ss;
    m_cblk2io->myStream->clear(std::ios_base::failbit);
    // read the line via API ReadLine() and check ReadLine() returns kExtInternal
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_EQ(ReadLineResult.Error(), PerErrc::kExtInternal);
}

/// @brief This Test is to verify the ReadLine() API
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: Call ReadLine() when the internal myStream pointer is nullptr
///
/// **Test Result**: ReadLine() returns kExtInternal
TEST_F(cblk2io_UT, ReadLine_NullptrStream)
{
    m_cblk2io->myStream = nullptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    // read the line via API ReadLine() and check ReadLine() returns kExtInternal
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_FALSE(ReadLineResult);
    EXPECT_EQ(ReadLineResult.Error(), PerErrc::kExtInternal);
}

/// @brief This Test is to verify the ReadLine() API
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: Call ReadLine(), where GetCharImpl() catches a badbit
///
/// **Test Result**: ReadLine() returns kPhysicalStorageFailure
TEST_F(cblk2io_UT, ReadLine_PhysicalStorageFailure)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    // set the bad bit
    m_cblk2io->myStream->setstate(std::ios_base::badbit);

    // read the line via API ReadLine() and check ReadLine() returns kPhysicalStorageFailure
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_FALSE(ReadLineResult);
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief This Test is to verify the ReadLine() API
///
/// **Test Detail**: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// **Test Scenario**: Call ReadLine(), where GetCharImpl() catches the eofbit being set
///
/// **Test Result**: ReadLine() returns kIsEof
TEST_F(cblk2io_UT, ReadLine_EndOfFile)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    // set the eof bit
    m_cblk2io->myStream->setstate(std::ios_base::eofbit);

    // read the line via API ReadLine() and check ReadLine() returns kIsEof
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_FALSE(ReadLineResult);
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kIsEof);
}

/// @brief tell with empty stream
///
/// **Test Result**: return position 0
TEST_F(cblk2io_UT, TellEmpty)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    EXPECT_EQ(0U, m_cblk2io->GetPosition());
}

/// @brief GetPosition nullptr
///
/// **Test Result**: return position max
TEST_F(cblk2io_UT, GetPositionNullptr)
{
    m_cblk2io->myStream = nullptr;

    EXPECT_EQ(std::numeric_limits<uint64_t>::max(), m_cblk2io->GetPosition());
}

/// @brief get position when EOF bit is set
///
/// **Test Result**: return current position (not 0 or an error)
TEST_F(cblk2io_UT, GetPosition_EOF)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    char buffer[10U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 10);

    m_cblk2io->myStream->setstate(std::ios::eofbit);

    EXPECT_EQ(10U, m_cblk2io->GetPosition());
}

/// @brief SyncToFile success
///
/// **Test Result**: no error
TEST_F(cblk2io_UT, SyncToFile)
{

    EXPECT_CALL(*mockStreamBufferPtr, Sync()).Times(1).WillOnce(Return(0));

    auto result = m_cblk2io->SyncToFile();
    ASSERT_TRUE(result);
}

/// @brief SyncToFile fails
///
/// **Test Result**: error from "sync"
TEST_F(cblk2io_UT, SyncToFileFails)
{

    EXPECT_CALL(*mockStreamBufferPtr, Sync()).Times(1).WillOnce(Return(-1));

    auto result = m_cblk2io->SyncToFile();
    ASSERT_FALSE(result);
}

/// @brief set file size
///
/// **Test Result**: error because not implemeneted
TEST_F(cblk2io_UT, SetFileSizeNotImplemented)
{
    auto result = m_cblk2io->SetFileSize(100);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtNotImplemented);
}

/// @brief get peek value
///
/// **Test Result**: return failure
TEST_F(cblk2io_UT, PeekChar)
{

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), PerErrc::kExtInternal);
}

/// @brief get peek value, "myStream" not set
///
/// **Test Result**: return failure
TEST_F(cblk2io_UT, PeekCharMyStreamNotSet)
{
    m_cblk2io->myStream = nullptr;
    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), PerErrc::kExtInternal);
}

/// @brief get peek value
///
/// **Test Result**: return success
TEST_F(cblk2io_UT, PeekCharSuccess)
{

    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "1";
    m_cblk2io->m_nextPipeError.EmplaceValue(0);

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_TRUE(peekResult);
    EXPECT_EQ(peekResult.Value(), '1');
}

/// @brief get peek value
///
/// **Test Result**: return success
TEST_F(cblk2io_UT, PeekByteSuccess)
{

    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "1";
    m_cblk2io->m_nextPipeError.EmplaceValue(0);

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_TRUE(peekResult);
    EXPECT_EQ(peekResult.Value(), ara::core::Byte(0x31U));
}

/// @brief tell after writing stream
///
/// **Test Result**: return position after written bytes
TEST_F(cblk2io_UT, TellAfterWrite)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
}

/// @brief tell after writing and seeking stream
///
/// **Test Result**: return position after writing seeking<
TEST_F(cblk2io_UT, TellAfterWriteAndSeek)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
    EXPECT_TRUE(m_cblk2io->SetPosition(0));
    EXPECT_EQ(0U, m_cblk2io->GetPosition());
}

/// @brief GetPosition after writing,SetPositioning and reading stream
///
/// **Test Result**: return position after writing, SetPositioning and reading<
TEST_F(cblk2io_UT, TellAfterWriteAndSeekRead)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(1024u);

    char buffer[4096U];
    // with fill_rand undefined behaviour observed while reading the file with ReadText(n)
    // it string returned from read contains undefined string length which is not equal to
    // sent 'n' size
    // fill_rand(buffer, sizeof(buffer));
    memset(buffer, '1', 4096);
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));

    auto readResult = m_cblk2io->ReadText(1024);
    ASSERT_TRUE(readResult);
    auto readString = readResult.Value();
    ASSERT_EQ(stringToWrite.compare(0, 1024, readString.c_str()), 0)
        << "read data:\"" << readString << "\" mismatch with:\"" << stringToWrite.substr(0, 1024) << "\"";

    EXPECT_EQ(1024U, m_cblk2io->GetPosition());
}

/// @brief sizeof functionality
///
/// **Test Result**: void<
TEST_F(cblk2io_UT, clear)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(5u);

    char buffer[4096U];
    // with fill_rand undefined behaviour observed while reading the file with ReadText(n)
    // it string returned from read contains undefined string length which is not equal to
    // sent 'n' size
    // fill_rand(buffer, sizeof(buffer));
    memset(buffer, '1', 4096);
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));

    auto readResult = m_cblk2io->ReadText(1024);
    ASSERT_TRUE(readResult);
    auto readString = readResult.Value();
    ASSERT_EQ(stringToWrite.compare(0, 1024, readString.c_str()), 0)
        << "read data:\"" << readString << "\" mismatch with:\"" << stringToWrite.substr(0, 1024) << "\"";

    EXPECT_EQ(1024U, m_cblk2io->GetPosition());
}

/// @brief seeking around with stream, absolute positions
///
/// **Test Result**: return correct positions<
TEST_F(cblk2io_UT, SetPosition)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
    EXPECT_TRUE(m_cblk2io->SetPosition(0));
    EXPECT_EQ(0U, m_cblk2io->GetPosition());
    EXPECT_TRUE(m_cblk2io->SetPosition(1024));
    EXPECT_EQ(1024U, m_cblk2io->GetPosition());
    EXPECT_TRUE(m_cblk2io->SetPosition(3072));
    EXPECT_EQ(3072U, m_cblk2io->GetPosition());
    EXPECT_TRUE(m_cblk2io->SetPosition(2048));
    EXPECT_EQ(2048U, m_cblk2io->GetPosition());
}

/// @brief seeking around with stream, relative positions
///
/// **Test Result**: return correct positions<
TEST_F(cblk2io_UT, SeekWithDirection)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 0));
    EXPECT_EQ(0U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kCurrent, 1024));
    EXPECT_EQ(1024U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kCurrent, 2048));
    EXPECT_EQ(3072U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kCurrent, -1024));
    EXPECT_EQ(2048U, m_cblk2io->GetPosition());

    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kEnd, -1024));
    EXPECT_EQ(3072U, m_cblk2io->GetPosition());
    EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kEnd, -4096));
    EXPECT_EQ(0U, m_cblk2io->GetPosition());
}

/// @brief testing "IsEof", without failure
///
/// **Test Result**: bool after SetPosition to AtEOF and after SetPosition to AtBegin
TEST_F(cblk2io_UT, IsEof)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    *m_cblk2io->myStream.get() << "abc def";

    EXPECT_NO_THROW(m_cblk2io->SetPosition(7U));
    uint64_t currentPosition = 7U;
    EXPECT_TRUE(m_cblk2io->IsEof());
    EXPECT_EQ(currentPosition, m_cblk2io->GetPosition());

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0U));
    currentPosition = 0U;
    EXPECT_FALSE(m_cblk2io->IsEof());
    EXPECT_EQ(currentPosition, m_cblk2io->GetPosition());
}

/// @brief testing "IsEof", with nullptr failure
///
/// **Test Result**: negative result
TEST_F(cblk2io_UT, IsEofNullptr)
{
    m_cblk2io->myStream = nullptr;
    EXPECT_FALSE(m_cblk2io->IsEof());
}

/// @brief  SyncToFile ErrorHandling Test1
///
/// **Test Result**: return valid kExtInternal
TEST_F(cblk2io_UT, SyncToFile_ErrorHandling_StreamNull)
{
    m_cblk2io->myStream = nullptr;
    auto result = m_cblk2io->SyncToFile();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief PeekChar ErrorHandling Test1
///
/// **Test Result**: return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, PeekChar_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief PeekChar ErrorHandling Test2
///
/// **Test Result**: return valid kValidationFailed
TEST_F(cblk2io_UT, PeekChar_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief PeekByte ErrorHandling Test1
///
/// **Test Result**: return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, PeekByte_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief PeekByte ErrorHandling Test2
///
/// **Test Result**: return valid kValidationFailed
TEST_F(cblk2io_UT, PeekByte_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief GetChar myStream not set
///
/// **Test Result**: return valid kExtInternal
TEST_F(cblk2io_UT, GetChar_ErrorHandling_kExtInternal)
{
    m_cblk2io->myStream = nullptr;
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kExtInternal);
}

/// @brief GetChar ErrorHandling Test1
///
/// **Test Result**: return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, GetChar_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief GetByte ErrorHandling Test2
///
/// **Test Result**: return valid kValidationFailed
TEST_F(cblk2io_UT, GetByte_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto getResult = m_cblk2io->GetByte();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief GetByte success
///
/// **Test Result**: return successfully
TEST_F(cblk2io_UT, GetByte_Success)
{
    m_cblk2io->myStream = std::make_unique<std::stringstream>();
    m_cblk2io->m_nextPipeError.EmplaceValue(1u);
    char buffer[4096U];
    memset(buffer, 'a', sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_TRUE(m_cblk2io->SetPosition(0));
    auto getResult = m_cblk2io->GetByte();
    ASSERT_TRUE(getResult);
    EXPECT_EQ(getResult.Value(), ara::core::Byte('a'));
}

/// @brief GetFileContentSize
///
/// **Test Result**: return 10
TEST_F(cblk2io_UT, GetFileContentSize)
{
    // mock GetSize() calls
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(10U)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(false));

    EXPECT_EQ(10U, m_cblk2io->GetFileContentSize());
}

/// @brief GetSize with no size occupied
///
/// **Test Result**: return 0
TEST_F(cblk2io_UT, GetSizeEmpty)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(false));

    EXPECT_EQ(0U, m_cblk2io->GetSize());
}

/// @brief GetSize with getOccupiedSizeSingleObject returning an error
///
/// **Test Result**: return 0
TEST_F(cblk2io_UT, GetSizeWithGetOccupiedSizeSingleObjectFail)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(false));

    EXPECT_EQ(0U, m_cblk2io->GetSize());
}

/// @brief GetSize with size occupied on disk
///
/// **Test Result**: return 10
TEST_F(cblk2io_UT, GetSizeOnlyFromDisk)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(10U)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(false));

    EXPECT_EQ(10U, m_cblk2io->GetSize());
}

/// @brief GetSize with write data in buffer but not exceeding the block size
///
/// **Test Result**: return 5000
TEST_F(cblk2io_UT, GetSizeWriteDataInBufferButNotExceedingBlockSize)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(ara::core::Result<uint64_t>(5000U)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(true));
    EXPECT_CALL(*mockStreamBufferPtr, GetCurrentBlockId()).WillOnce(Return(0U));

    EXPECT_EQ(5000U, m_cblk2io->GetSize());
}

/// @brief GetSize with write data in buffer and file size on disk
///
/// **Test Result**: return 30
TEST_F(cblk2io_UT, GetSizeWriteDataInBufferAndFile)
{
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(10U)));
    EXPECT_CALL(*mockStreamBufferPtr, HasWriteDataInBuffer()).WillOnce(Return(true));
    EXPECT_CALL(*mockStreamBufferPtr, GetCurrentBlockId()).WillOnce(Return(0U));
    EXPECT_CALL(*mockStreamBufferPtr, GetBufferLength()).WillOnce(Return(30U));

    EXPECT_EQ(30U, m_cblk2io->GetSize());
}

/// @brief getRecoveredFlag
///
/// **Test Result**: return valid kExtInternal
TEST_F(cblk2io_UT, getRecoveredFlag)
{
    auto result = m_cblk2io->getRecoveredFlag();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and getRecoveredFlag
///
/// **Test Result**: no error
TEST_F(cblk2io_UT, connectgetRecoveredFlag)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue()));
    auto clrResult = m_cblk2io->getRecoveredFlag();
    ASSERT_TRUE(clrResult);
}

/// @brief clearRecoveredFlag
///
/// **Test Result**: return valid kExtInternal
TEST_F(cblk2io_UT, clearRecoveredFlag)
{
    auto result = m_cblk2io->clearRecoveredFlag();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and clearRecoveredFlag
///
/// **Test Result**: no error
TEST_F(cblk2io_UT, connectclearRecoveredFlag)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, clearRecoveredFlag()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto clrResult = m_cblk2io->clearRecoveredFlag();
    ASSERT_TRUE(clrResult);
}

}  // namespace blk2io_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
