/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/stream_buffer.h"

#include "tests/mocks/mock_driver.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_pipe.h"

// this MUST be included after the real stream_buffer header
#include "ara/per/per_error_domain.h"

#include "tests/mocks/mock_streambuffer.h"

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

    static void
    SetUpTestCase()
    {
        mockStreamBufferPtr = new MockStreamBuffer(nullptr);
    }

    static void
    TearDownTestCase()
    {
        delete mockStreamBufferPtr;
    }

    void
    SetUp() override
    {
        m_mockPipe = std::make_unique<MockCIPipe>();
        std::srand(static_cast<uint32_t>(std::time(nullptr)));
        m_cblk2io = new CBlk2Io();

        m_rawMockPipe = dynamic_cast<MockCIPipe*>(m_mockPipe.get());

        m_mockDriver = std::make_shared<MockCDriver>();
        m_rawMockDriver = dynamic_cast<MockCDriver*>(m_mockDriver.get());
    }

    void
    TearDown() override
    {
        delete m_cblk2io;

        ASSERT_TRUE(Mock::VerifyAndClearExpectations(m_rawMockPipe));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockStreamBufferPtr));
    }

    static void
    fill_rand(char* buffer, int size)
    {
        for (auto i = 0; i < size; ++i)
        {
            buffer[i] = static_cast<char>(rand());
        }
    }

    CBlk2Io* m_cblk2io;
};

// Pipe function seems not to be implemented, so no tests done until implementation is finished !!!

/// @brief create and destroy CBlk2Io without data
/// result  no exception
TEST_F(cblk2io_UT, CreateAndDestroyEmpty)
{
    // nothing to do here, "SetUp" and "TearDown" do the job
}

/// @brief create and destroy CBlk2Io with data
/// result  no exception
TEST_F(cblk2io_UT, CreateAndDestroyIoStreamBufferSet)
{
    m_cblk2io->myStream = new std::stringstream;
}

/// @brief get data from eof stream
/// result  end of file
TEST_F(cblk2io_UT, GetCharEof)
{
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kIsEof);
}

/// @brief get data from eof stream
/// result  end of file
TEST_F(cblk2io_UT, GetCharBad)
{
    m_cblk2io->myStream->setstate(std::ios::badbit);
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief get data from nullptr stream
/// result  end of file
TEST_F(cblk2io_UT, GetCharNullPtr)
{
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kExtInternal);
}

/// @brief get data from empty stream
/// result  end of file
TEST_F(cblk2io_UT, GetCharEmptyStream)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief read
/// result  always error
TEST_F(cblk2io_UT, read)
{
    auto result = m_cblk2io->read(nullptr, 0);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief recover
/// result  always error
TEST_F(cblk2io_UT, recover)
{
    auto result = m_cblk2io->recover(nullptr, 0);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info connectDriver
/// result  Driver was sucessfully connected
TEST_F(cblk2io_UT, connectDriver)
{
    auto connectResult = m_cblk2io->connectDriver(m_mockDriver);
    EXPECT_EQ(connectResult.Error(), PerErrc::kExtInternal);
}

/// @brief get info of SetPosition with nullptr
/// result  Read returns kExtInternal error
TEST_F(cblk2io_UT, SetPosition_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    auto readResult = m_cblk2io->SetPosition(0U);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief set position when EOF bit is set
/// result  Read returns kExtInternal error
TEST_F(cblk2io_UT, SetPosition_EOF)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    // Fail bit is set along with eof bit, when the eof was reached during read operation
    m_cblk2io->myStream->setstate(std::ios::failbit);
    auto result = m_cblk2io->SetPosition(0U);
    ASSERT_TRUE(result);
}

/// @brief get info of MovePosition with nullptr
/// result  Read returns kExtInternal error
TEST_F(cblk2io_UT, MovePosition_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    auto readResult = m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 0U);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief move position when EOF bit is set
/// result  Read returns kExtInternal error
TEST_F(cblk2io_UT, MovePosition_EOF)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios::eofbit);
    // Fail bit is set along with eof bit, when the eof was reached during read operation
    m_cblk2io->myStream->setstate(std::ios::failbit);

    auto result = m_cblk2io->MovePosition(ara::per::Origin::kBeginning, 0U);
    ASSERT_TRUE(result);
}

/// @brief get info of ReadText reading a empty file
/// result  ReadText returns kIsEof error
TEST_F(cblk2io_UT, ReadText_EmptyFile)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief get info of ReadText nullptr
/// result  ReadText returns kExtInternal error
TEST_F(cblk2io_UT, ReadText_Nullptr)
{
    m_cblk2io->myStream = nullptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal));
}

/// @brief get info of ReadText reading a single line
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_singleLine)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));

    auto readResult = m_cblk2io->ReadText();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    ASSERT_EQ(readResult.Value(), "abc def");
    // check IsEof is reached after ReadText

    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief get info of ReadText reading a multiple line
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_multipleLine)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc\ndef";
    m_cblk2io->myStream = string_ptr;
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
/// result  ReadText returns kIsEof when file is at the end
TEST_F(cblk2io_UT, ReadText_Eof_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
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
/// result  ReadText returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadText_FilestreamFail_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadText again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadText();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief ReadText n on a empty file
/// result  ReadText_n returns kIsEof error
TEST_F(cblk2io_UT, ReadText_N_EmptyFile)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    auto readResult = m_cblk2io->ReadText(4);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kIsEof));
}

/// @brief get info of ReadText reading n char
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_data)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(5);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc d");
}

/// @brief get info of ReadText reading n char
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_over128_data)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
                   "g10abc def 11abc def 12abc def 13";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(130);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(),
              "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
              "g10abc def 11abc def 12abc def 1");
}

/// @brief get info of ReadText reading n char
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_just128_data)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
                   "g10abc def 11abc def 12abc def 13";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadText read all the data till IsEof

    auto readResult = m_cblk2io->ReadText(128);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(),
              "abc def g1abc def g2abc def g3abc def g4abc def g5abc def g6abc def g7abc def g8abc def g9abc def "
              "g10abc def 11abc def 12abc def");
}

/// @brief get info of ReadText reading n char exceeding IsEof
/// result  ReadText returns positive result
TEST_F(cblk2io_UT, ReadText_N_data_EXCEEDING_FILE)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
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
/// result  ReadText returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadText_N_FilestreamFail_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadText again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadText(3);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief RecoverData_data
/// result RecoverData returns the recovered data
TEST_F(cblk2io_UT, RecoverData_data)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // RecoverData return the recovered block

    auto readResult = m_cblk2io->RecoverData();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    EXPECT_EQ(readResult.Value(), "abc def");
}

/// @brief get info of ReadBinary reading a single line
/// result  ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_singleLine)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    // check IsEof is reached after ReadBinary
    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief get info of ReadBinary reading a multiple line
/// result  ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_multipleLine)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc\ndef";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    m_cblk2io->SetPosition(0);
    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_TRUE(readResult) << readResult.Error().Message();
    // check IsEof is reached after ReadBinary
    ASSERT_TRUE(m_cblk2io->IsEof());
}

/// @brief ReadBinary_Eof_ErrorTest
/// result  ReadBinary returns kIsEof when file is at the end
TEST_F(cblk2io_UT, ReadBinary_Eof_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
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
/// result  ReadBinary returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadBinary_FilestreamFail_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadBinary again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadBinary();
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief get info of ReadBinary reading n Bytes
/// result  ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_N_data)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(7u);

    // ReadBinary read all the data till IsEof

    auto readResult = m_cblk2io->ReadBinary(3);
    ASSERT_TRUE(readResult) << readResult.Error().Message();
}

/// @brief get info of ReadBinary reading n char exceeding IsEof
/// result  ReadBinary returns positive result
TEST_F(cblk2io_UT, ReadBinary_N_data_EXCEEDING_FILE)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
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
/// result  ReadBinary returns kValidationFailed when filestream fails
TEST_F(cblk2io_UT, ReadBinary_N_FilestreamFail_ErrorTest)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->myStream->setstate(std::ios_base::goodbit);
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);
    // call ReadBinary again after file has already reached IsEof

    auto readResult = m_cblk2io->ReadBinary(3);
    ASSERT_FALSE(readResult);
    ASSERT_EQ(readResult.Error().Value(),
              static_cast<ara::per::PerErrorDomain::CodeType>(ara::per::PerErrc::kValidationFailed));
}

/// @brief get info of Write
/// result  result equals to internal error
TEST_F(cblk2io_UT, Write)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto writeResult = m_cblk2io->write(block, blockId, testBlockSize);
    ASSERT_FALSE(writeResult);
    EXPECT_EQ(writeResult.Error(), PerErrc::kExtInternal);
}

/// @brief get info ioctl for sync
/// result  assert false
TEST_F(cblk2io_UT, ioctl_sync)
{
    auto result = m_cblk2io->ioctl(PipeIoctl::SYNC);
    ASSERT_FALSE(result);
}

/// @brief get info ioctl for reset
/// result  Assert false
TEST_F(cblk2io_UT, ioctl_reset)
{
    EXPECT_CALL(*mockStreamBufferPtr, mreset());
    auto result = m_cblk2io->ioctl(PipeIoctl::RESET);
    ASSERT_FALSE(result);
}

/// @brief get info of connectPipe and ioctl
/// result  Assert true
TEST_F(cblk2io_UT, ioctl_next)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);

    EXPECT_CALL(*m_rawMockPipe, ioctl(_, _)).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    auto ioctlResult = m_cblk2io->ioctl(PipeIoctl::SYNC);
    ASSERT_TRUE(ioctlResult);
}

/// @brief get info PipeReadFwd
/// result  result equals to internal error
TEST_F(cblk2io_UT, PipeReadFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->PipeReadFwd(block, blockId);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and PipeReadFwd
/// result  read value shall be displayed
TEST_F(cblk2io_UT, connectPipeReadFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, read(_, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(4294967295U)));
    auto readFwdResult = m_cblk2io->PipeReadFwd(block, blockId);
    EXPECT_EQ(readFwdResult.Value(), 4294967295);
}

/// @brief get info PipeWriteFwd
/// result  result equals to internal error
TEST_F(cblk2io_UT, PipeWriteFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    auto result = m_cblk2io->PipeWriteFwd(block, blockId, testBlockSize);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and PipeWriteFwd
/// result  write value shall be displayed
TEST_F(cblk2io_UT, connectPipeWriteFwd)
{
    uint8_t block[testBlockSize];
    uint32_t blockId = 0;
    const uint32_t testDataSize = 2147483647;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, write(_, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testDataSize)));
    auto writeFwdResult = m_cblk2io->PipeWriteFwd(block, blockId, testDataSize);
    EXPECT_EQ(writeFwdResult.Value(), testDataSize);
}

/// @brief get info PipeIoctlFwd with reset
/// result  Assert false
TEST_F(cblk2io_UT, PipeIoctlFwd_Reset)
{
    EXPECT_CALL(*mockStreamBufferPtr, mreset());
    auto result = m_cblk2io->PipeIoctlFwd(PipeIoctl::RESET);
    ASSERT_FALSE(result);
}

/// @brief get info PipeIoctlFwd with sync
/// result  Assert false
TEST_F(cblk2io_UT, PipeIoctlFwd_Sync)
{
    auto result = m_cblk2io->PipeIoctlFwd(PipeIoctl::SYNC);
    ASSERT_FALSE(result);
}

/// @brief get info of connectPipe and PipeIoctlFwd
/// result  Assert True
TEST_F(cblk2io_UT, connectPipeIoctlFwd)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);

    EXPECT_CALL(*m_rawMockPipe, ioctl(_, _)).WillRepeatedly(Return(ara::core::Result<void>::FromValue()));

    auto ioctlResult = m_cblk2io->PipeIoctlFwd(PipeIoctl::SYNC);
    ASSERT_TRUE(ioctlResult);
}

/// @brief get info of seek_p
/// result  result equals to internal error
TEST_F(cblk2io_UT, seek_p)
{
    uint32_t blockId = 0;
    auto result = m_cblk2io->seek_p(blockId);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of tell_p
/// result  result equals to internal error
TEST_F(cblk2io_UT, tell_p)
{
    auto result = m_cblk2io->tell_p();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe
/// result  Assert true
TEST_F(cblk2io_UT, connectPipe)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result) << "connect pipe failed";
}

/// @brief get data from end of a stream
/// result  end of file
TEST_F(cblk2io_UT, getStreamAtEnd)
{
    m_cblk2io->myStream = new std::stringstream;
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
/// result  correct data
TEST_F(cblk2io_UT, GetCharSuccess)
{
    m_cblk2io->myStream = new std::stringstream;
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
/// result  correct number of bytes written
TEST_F(cblk2io_UT, WriteText)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(sizeof(buffer), m_cblk2io->GetPosition());
}

/// @brief write withNullptr
/// result  kNotInitialised returned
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

/// Unit Test to check WriteBinary method of cblk2io class is successful if the input argument is valid
TEST_F(cblk2io_UT, WriteBinary)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    ara::core::Byte buffer[4096U];
    std::memset(buffer, '1', 4096);

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(buffer, sizeof(buffer))));
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(sizeof(buffer), m_cblk2io->GetPosition());
}

/// Unit Test to check WriteBinary method of cblk2io class is failing if the span<byte> to be written to file is zero in
/// size
TEST_F(cblk2io_UT, WriteBinary_size_zero_bytes)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    ara::core::Byte buffer[0];

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(buffer, sizeof(buffer))));
}

/// Unit Test to check WriteBinary method of cblk2io class to sanitize if the span<byte> points to a nullptr
TEST_F(cblk2io_UT, WriteBinary_span_nullptr_size_greater_than_zero)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    EXPECT_FALSE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(nullptr, std::size_t(10))));
}

/// Unit Test to check WriteBinary method of cblk2io class to sanitize if the span<byte> points to a nullptr and size
/// zero
TEST_F(cblk2io_UT, WriteBinary_span_nullptr_size_zero)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    EXPECT_TRUE(m_cblk2io->WriteBinary(ara::core::Span<ara::core::Byte>(nullptr, std::size_t(0))));
}

/// @brief write string to stream
/// result  correct number of bytes written
TEST_F(cblk2io_UT, WriteString)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    const char buffer[] = "teststring";
    ara::core::StringView str_view(buffer);

    EXPECT_NO_THROW(*m_cblk2io << str_view);
    EXPECT_EQ(0, memcmp(buffer, string_ptr->str().c_str(), sizeof(buffer)));
    EXPECT_EQ(strlen(buffer), m_cblk2io->GetPosition());
}

/// @brief This Test is to verify the ReadLine() API that it reads the complete line of characters into a
/// String.advancing the current position accordingly
///
/// Test details: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: write a line-"Get line extracted :\n" to stringstream via cblk2io::WriteText() and read back this
/// line from it via ReadLine(). Expected Result:ReadLine() reads the line "Get line extracted :\n" successfully
TEST_F(cblk2io_UT, ReadLine)
{
    // create the stringstream object
    auto string_ptr = new std::stringstream;
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = string_ptr;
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
/// Test details: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: read the line from empty stringstream via ReadLine().
/// Expected Result:ReadLine() returns error
TEST_F(cblk2io_UT, ReadLine_ReadEmptyFile)
{
    // create the stringstream object
    auto string_ptr = new std::stringstream;
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = string_ptr;
    // read the line via API ReadLine() and check it is returning a error as the stream is empty

    EXPECT_FALSE(m_cblk2io->ReadLine('\n'));
}

/// @brief This Test is to verify the ReadLine() API.
///
/// Test details: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine(). Expected Result:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_ReadUntilEof)
{
    // create the stringstream object
    auto string_ptr = new std::stringstream;
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = string_ptr;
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
/// Test details: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine(). Expected Result:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_PhysicalStorageError)
{
    // create the stringstream object
    auto string_ptr = new std::stringstream;
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // set the bad bit
    string_ptr->setstate(std::ios_base::badbit);
    // read the line via API ReadLine() and check ReadLine() returns kPhysicalStorageFailure
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief This Test is to verify the ReadLine() API
///
/// Test details: As it is a unit test, it is not necessary to test stream APIs,rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: write a line without delimiter "Get line extracted :" to stringstream via cblk2io::WriteText() and
/// read back this line which until EOF from it via ReadLine(). Expected Result:ReadLine() reads the line "Get line
/// extracted :" successfully
TEST_F(cblk2io_UT, ReadLine_InternalError)
{
    // create the stringstream object
    auto string_ptr = new std::stringstream;
    // assign the iostream pointer(myStream) to stringstream
    m_cblk2io->myStream = string_ptr;

    EXPECT_NO_THROW(m_cblk2io->SetPosition(0));
    // set the fail bit
    std::stringstream ss;
    string_ptr->clear(std::ios_base::failbit);
    // read the line via API ReadLine() and check ReadLine() returns kExtInternal
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_EQ(ReadLineResult.Error(), PerErrc::kExtInternal);
}

/// @brief This Test is to verify the ReadLine() API
///
/// Test details: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: Call ReadLine() when the internal myStream pointer is nullptr
///
/// Expected Result: ReadLine() returns kExtInternal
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
/// Test details: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: Call ReadLine(), where GetCharImpl() catches a badbit
///
/// Expected Result: ReadLine() returns kPhysicalStorageFailure
TEST_F(cblk2io_UT, ReadLine_PhysicalStorageFailure)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;
    m_cblk2io->m_nextPipeError.EmplaceValue(0u);

    // set the bad bit
    string_ptr->setstate(std::ios_base::badbit);

    // read the line via API ReadLine() and check ReadLine() returns kPhysicalStorageFailure
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_FALSE(ReadLineResult);
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief This Test is to verify the ReadLine() API
///
/// Test details: As it is a unit test, it is not necessary to test stream APIs, rather it is intented to test the
/// internal behaviour of the cblk2io::ReadLine() API. Hence the iostream pointer(m_cblk2io->myStream) of cblk2io object
/// is assigned with stringstream.
///
/// Test Scenario: Call ReadLine(), where GetCharImpl() catches the eofbit being set
///
/// Expected Result: ReadLine() returns kIsEof
TEST_F(cblk2io_UT, ReadLine_EndOfFile)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    // set the eof bit
    string_ptr->setstate(std::ios_base::eofbit);

    // read the line via API ReadLine() and check ReadLine() returns kIsEof
    auto ReadLineResult = m_cblk2io->ReadLine('\n');
    EXPECT_FALSE(ReadLineResult);
    EXPECT_EQ(ReadLineResult.Error(), ara::per::PerErrc::kIsEof);
}

/// @brief tell with empty stream
/// result  return position 0
TEST_F(cblk2io_UT, TellEmpty)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    EXPECT_EQ(0U, m_cblk2io->GetPosition());
}

/// @brief GetPosition nullptr
/// result  return position max
TEST_F(cblk2io_UT, GetPositionNullptr)
{
    m_cblk2io->myStream = nullptr;

    EXPECT_EQ(std::numeric_limits<uint64_t>::max(), m_cblk2io->GetPosition());
}

/// @brief get position when EOF bit is set
/// result return current position (not 0 or an error)
TEST_F(cblk2io_UT, GetPosition_EOF)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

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
/// result  no error
TEST_F(cblk2io_UT, SyncToFile)
{

    EXPECT_CALL(*mockStreamBufferPtr, Sync()).Times(1).WillOnce(Return(0));

    auto result = m_cblk2io->SyncToFile();
    ASSERT_TRUE(result);
}

/// @brief SyncToFile fails
/// result  error from "sync"
TEST_F(cblk2io_UT, SyncToFileFails)
{

    EXPECT_CALL(*mockStreamBufferPtr, Sync()).Times(1).WillOnce(Return(-1));

    auto result = m_cblk2io->SyncToFile();
    ASSERT_FALSE(result);
}

/// @brief set file size
/// result  error because not implemeneted
TEST_F(cblk2io_UT, SetFileSizeNotImplemented)
{
    auto result = m_cblk2io->SetFileSize(100);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtNotImplemented);
}

/// @brief get peek value
/// result  return failure
TEST_F(cblk2io_UT, PeekChar)
{

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), PerErrc::kExtInternal);
}

/// @brief get peek value, "myStream" not set
/// result  return failure
TEST_F(cblk2io_UT, PeekCharMyStreamNotSet)
{
    m_cblk2io->myStream = nullptr;
    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), PerErrc::kExtInternal);
}

/// @brief get peek value
/// result  return success
TEST_F(cblk2io_UT, PeekCharSuccess)
{

    auto string_ptr = new std::stringstream;
    *string_ptr << "1";
    m_cblk2io->m_nextPipeError.EmplaceValue(0);
    m_cblk2io->myStream = string_ptr;

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_TRUE(peekResult);
    EXPECT_EQ(peekResult.Value(), '1');
}

/// @brief get peek value
/// result  return success
TEST_F(cblk2io_UT, PeekByteSuccess)
{

    auto string_ptr = new std::stringstream;
    *string_ptr << "1";
    m_cblk2io->m_nextPipeError.EmplaceValue(0);
    m_cblk2io->myStream = string_ptr;

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_TRUE(peekResult);
    EXPECT_EQ(peekResult.Value(), ara::core::Byte(0x31U));
}

/// @brief tell after writing stream
/// result  return position after written bytes
TEST_F(cblk2io_UT, TellAfterWrite)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

    char buffer[4096U];
    fill_rand(buffer, sizeof(buffer));
    ara::core::String stringToWrite;
    for (char ch : buffer) stringToWrite += ch;

    EXPECT_TRUE(m_cblk2io->WriteText(stringToWrite));
    EXPECT_EQ(4096U, m_cblk2io->GetPosition());
}

/// @brief tell after writing and seeking stream
/// result  return position after writing seeking<
TEST_F(cblk2io_UT, TellAfterWriteAndSeek)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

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
/// result  return position after writing, SetPositioning and reading<
TEST_F(cblk2io_UT, TellAfterWriteAndSeekRead)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;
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
/// result  void<
TEST_F(cblk2io_UT, clear)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;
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
/// result  return correct positions<
TEST_F(cblk2io_UT, SetPosition)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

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
/// result  return correct positions<
TEST_F(cblk2io_UT, SeekWithDirection)
{
    auto string_ptr = new std::stringstream;
    m_cblk2io->myStream = string_ptr;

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

    // Enable when Feature #17535 (Seek from END) is implemented
    // EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kEnd, -1024));
    // EXPECT_EQ(3072U, m_cblk2io->GetPosition());
    // EXPECT_NO_THROW(m_cblk2io->MovePosition(ara::per::Origin::kEnd, -4096));
    // EXPECT_EQ(0U, m_cblk2io->GetPosition());
    auto fromEndRes { m_cblk2io->MovePosition(ara::per::Origin::kEnd, -1024) };
    EXPECT_EQ(fromEndRes.Error(), PerErrc::kExtNotImplemented);
}

/// @brief testing "IsEof", without failure
/// return bool after SetPosition to AtEOF and after SetPosition to AtBegin
TEST_F(cblk2io_UT, IsEof)
{
    auto string_ptr = new std::stringstream;
    *string_ptr << "abc def";
    m_cblk2io->myStream = string_ptr;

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
/// result  negative result
TEST_F(cblk2io_UT, IsEofNullptr)
{
    m_cblk2io->myStream = nullptr;
    EXPECT_FALSE(m_cblk2io->IsEof());
}

/// @brief  SyncToFile ErrorHandling Test1
/// result  return valid kExtInternal
TEST_F(cblk2io_UT, SyncToFile_ErrorHandling_StreamNull)
{
    m_cblk2io->myStream = nullptr;
    auto result = m_cblk2io->SyncToFile();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief PeekChar ErrorHandling Test1
/// result  return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, PeekChar_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief PeekChar ErrorHandling Test2
/// result  return valid kValidationFailed
TEST_F(cblk2io_UT, PeekChar_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto peekResult = m_cblk2io->PeekChar();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief PeekByte ErrorHandling Test1
/// result  return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, PeekByte_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief PeekByte ErrorHandling Test2
/// result  return valid kValidationFailed
TEST_F(cblk2io_UT, PeekByte_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto peekResult = m_cblk2io->PeekByte();
    ASSERT_FALSE(peekResult);
    EXPECT_EQ(peekResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief GetChar myStream not set
/// result  return valid kExtInternal
TEST_F(cblk2io_UT, GetChar_ErrorHandling_kExtInternal)
{
    m_cblk2io->myStream = nullptr;
    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), PerErrc::kExtInternal);
}

/// @brief GetChar ErrorHandling Test1
/// result  return valid kPhysicalStorageFailure
TEST_F(cblk2io_UT, GetChar_ErrorHandling_kPhysicalStorageFailure)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kPhysicalStorageFailure);

    auto getResult = m_cblk2io->GetChar();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), ara::per::PerErrc::kPhysicalStorageFailure);
}

/// @brief GetByte ErrorHandling Test2
/// result  return valid kValidationFailed
TEST_F(cblk2io_UT, GetByte_ErrorHandling_kValidationFailed)
{
    m_cblk2io->m_nextPipeError.EmplaceError(ara::per::PerErrc::kValidationFailed);

    auto getResult = m_cblk2io->GetByte();
    ASSERT_FALSE(getResult);
    EXPECT_EQ(getResult.Error(), ara::per::PerErrc::kValidationFailed);
}

/// @brief GetSize
/// result  return 0 (not implemented)
TEST_F(cblk2io_UT, GetSize)
{
    EXPECT_EQ(0U, m_cblk2io->GetSize());
}

/// @brief getRecoveredFlag
/// result  return valid kExtInternal
TEST_F(cblk2io_UT, getRecoveredFlag)
{
    auto result = m_cblk2io->getRecoveredFlag();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and getRecoveredFlag
/// result no error
TEST_F(cblk2io_UT, connectgetRecoveredFlag)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue()));
    auto clrResult = m_cblk2io->getRecoveredFlag();
    ASSERT_TRUE(clrResult);
}

/// @brief clearRecoveredFlag
/// result  return valid kExtInternal
TEST_F(cblk2io_UT, clearRecoveredFlag)
{
    auto result = m_cblk2io->clearRecoveredFlag();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief get info of connectPipe and clearRecoveredFlag
/// result no error
TEST_F(cblk2io_UT, connectclearRecoveredFlag)
{
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, clearRecoveredFlag()).WillOnce(Return(ara::core::Result<void>::FromValue()));
    auto clrResult = m_cblk2io->clearRecoveredFlag();
    ASSERT_TRUE(clrResult);
}

/// @brief GetExtendedSize
/// result  return 0(error)
TEST_F(cblk2io_UT, GetExtendedSize)
{
    uint32_t testFileSize = 0u;
    auto size = m_cblk2io->getExtendedSize(testFileSize);
    ASSERT_TRUE(size == testFileSize);
}

/// @brief get info of connectPipe and getExtendedSize
/// result no error
TEST_F(cblk2io_UT, connectGetExtendedSize)
{
    uint32_t testFileSize = 0u;
    auto result = m_cblk2io->connectPipe(std::move(m_mockPipe));
    ASSERT_TRUE(result);
    EXPECT_CALL(*m_rawMockPipe, getExtendedSize(testFileSize)).WillOnce(Return(0u));
    auto size = m_cblk2io->getExtendedSize(testFileSize);
    ASSERT_TRUE(size == testFileSize);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
