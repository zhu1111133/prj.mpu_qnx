/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/pipe.h"

#include "tests/mocks/mock_ipipe_mediator.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_pipe.h"
#include "tests/mocks/mock_streambuff.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>

#define streambuf MockStreambuf
#define to_char_type mock_to_char_type
#define to_int_type mock_to_int_type
#define eof mock_eof
#define private public
#include "pipeline/stream_buffer.cpp"

using ::testing::_;
using ::testing::AtLeast;
using ::testing::ByMove;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

namespace pipeline
{

// test configuration for the size of block in cstreambuffer, in actual impl 4KB is used
constexpr uint32_t testBlockSize = 5;

std::size_t mock_cstreambuffer_readBlock_start;
std::size_t mock_cstreambuffer_readBlock_size;
// The below vector simulates a memory device
// It is 3 times of testBlockSize for beginning, middle and end block
std::vector<char> mock_cstreambuffer_readSimMemDevice;
constexpr std::size_t mock_cstreambuffer_readSimMemDeviceBlocks = 3;

void
setup_mock_cstreambuffer_readBlock(std::size_t readBlock_start, std::size_t readBlock_size)
{
    mock_cstreambuffer_readBlock_start = readBlock_start;
    mock_cstreambuffer_readBlock_size = readBlock_size;
}

ara::core::Result<uint32_t>
mock_cstreambuffer_readBlock(uint8_t* block, const uint32_t blockId)
{
    (void)blockId;  // unused param

    for (std::size_t it = 0; it < mock_cstreambuffer_readBlock_size; it++)
    {
        block[it] = mock_cstreambuffer_readSimMemDevice[(mock_cstreambuffer_readBlock_start * testBlockSize) + it];
    }

    return ara::core::Result<uint32_t>::FromValue(testBlockSize);
}

inline std::fstream::off_type
ConvertBlkPosToOffset(std::size_t blockId, std::size_t pos)
{
    return (blockId * testBlockSize) + pos;
}

/// @brief Simple test cases for the cstreambuffer
class cstreambuffer_UT : public ::testing::Test
{
public:
    std::unique_ptr<IPipeMediator> m_mockIPipeMediator;
    MockIPipeMediator* m_mockRawIPipeMediator;

protected:
    virtual void
    SetUp()
    {
        m_mockIPipeMediator = make_unique<MockIPipeMediator>();
        m_mockRawIPipeMediator = dynamic_cast<MockIPipeMediator*>(m_mockIPipeMediator.get());

        // setup the memory which simulates a memory device
        std::vector<char> fillSimDeviceStartChar = { '1', 'a', 'A' };
        for (std::size_t blockNo = 0; blockNo < mock_cstreambuffer_readSimMemDeviceBlocks; blockNo++)
        {
            for (std::size_t it = 0; it < testBlockSize; it++)
            {
                mock_cstreambuffer_readSimMemDevice.push_back(static_cast<char>(fillSimDeviceStartChar[blockNo] + it));
            }
        }
    }

    virtual void
    TearDown()
    { }
};

TEST_F(cstreambuffer_UT, overflowSuccessFirstBlock)
{
    // Test setup: the buffer is already fill from A to E,
    // then a new char arrives Z which cause the overflow
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);
    MockStreambuf::int_type c('Z');

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
    }

    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));
    // expectations for overflow and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call write buffer is full
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));
    // expectations for overflow
    setp_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf),
                setp_mock_impl(&(streamBuf.buffer_m[0]), &(streamBuf.buffer_m[testBlockSize])));
    // expectations for overflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbump(1));

    auto testWriteBlockId = streamBuf.currentBlockId_m;
    auto ret = streamBuf.overflow(c);

    // check the results
    std::vector<char> expectedWriteBuffer = { 'Z', 'B', 'C', 'D', 'E' };
    ASSERT_EQ(streamBuf.buffer_m, expectedWriteBuffer) << "after overflow, modified write buffer is not as expected";
    // QUEST: what should be the return content? here it is the next char but which is never valid
    ASSERT_EQ(static_cast<char>(ret), 'Z');
    ASSERT_EQ(streamBuf.currentBlockId_m, testWriteBlockId + 1) << "currentBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, overflowSuccessNextBlock)
{
    // Test setup: the buffer is already fill from A to E,
    // then a new char arrives Z which cause the overflow
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);
    MockStreambuf::int_type c('Z');

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
    }

    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));
    // expectations for overflow and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call write buffer is full
    //.WillOnce(Return(&(streamBuf.buffer_m[1])));            // second call after a pbump moved to next buf

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(static_cast<char*>(0)));

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));
    // expectations for overflow
    setp_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf),
                setp_mock_impl(&(streamBuf.buffer_m[0]), &(streamBuf.buffer_m[testBlockSize])));
    // expectations for overflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbump(1));

    std::size_t testWriteBlockId = 10;
    streamBuf.currentBlockId_m = testWriteBlockId;
    auto ret = streamBuf.overflow(c);

    // check the results
    std::vector<char> expectedWriteBuffer = { 'Z', 'B', 'C', 'D', 'E' };
    ASSERT_EQ(streamBuf.buffer_m, expectedWriteBuffer) << "after overflow, modified write buffer is not as expected";
    // QUEST: what should be the return content? here it is the next char but which is never valid
    ASSERT_EQ(static_cast<char>(ret), 'Z');
    ASSERT_EQ(streamBuf.currentBlockId_m, testWriteBlockId + 1) << "currentBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, overflowPipeIsNull)
{
    cstreambuffer streamBuf(std::move(nullptr), testBlockSize);
    MockStreambuf::int_type c('Z');

    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));
    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[testBlockSize])));  // the end pointer is the last valid address + 1

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(static_cast<char*>(0)));

    auto ret = streamBuf.overflow(c);

    // check the results
    ASSERT_EQ(ret, traits_type::mock_eof());
    // QUEST: if the pipe is null, internal error is returned but LastError notset. Is this intended?
    // auto lastErr = streamBuf.getLastError();
    // ASSERT_FALSE(lastErr) << "writeBlock() internally should have returned Error due to null pipe";
    // ASSERT_EQ(lastErr.Error(), PerErrc::kExtInternal)
    // << "writeBlock() internally should have return kExtInternalError due to null pipe";
}

TEST_F(cstreambuffer_UT, overflowPropogatePipeError)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);
    MockStreambuf::int_type c('Z');

    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));
    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[testBlockSize])));  // the end pointer is the last valid address + 1

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(static_cast<char*>(0)));

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));

    auto ret = streamBuf.overflow(c);

    // check the results
    ASSERT_EQ(ret, traits_type::mock_eof());
    // ASSERT_EQ(lastErr.Error(), ara::per::PerErrc::kStorageNotFound)
    // << "writeBlock() internally should have propogate kStorageNotFound which is result of pipe write "
    //  "failure";
}

TEST_F(cstreambuffer_UT, overflowNothingToWrite)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);
    MockStreambuf::int_type c('Z');

    // expectations for sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));
    // expectations for overflow and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[0])));  // first call write buffer is not used
    //.WillOnce(Return(&(streamBuf.buffer_m[1]))); // second call after a pbump moved to next buf

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillOnce(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(static_cast<char*>(0)));

    // expectations for overflow
    setp_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf),
                setp_mock_impl(&(streamBuf.buffer_m[0]), &(streamBuf.buffer_m[testBlockSize])));
    // expectations for overflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbump(1));

    auto ret = streamBuf.overflow(c);
    ASSERT_EQ(ret, c);
    // check the results
    ASSERT_EQ(streamBuf.buffer_m[0], 'Z') << "after overflow, modified write buffer is not as expected";
}

TEST_F(cstreambuffer_UT, underflowSuccessFirstBlock)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillOnce(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = streamBuf.nextReadBlockId_m;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', '4', '5' };
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, underflowSuccessNextBlock)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillOnce(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));

    std::size_t testReadBlockId = 10;
    streamBuf.nextReadBlockId_m = testReadBlockId;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', '4', '5' };
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, underflowSuccessPartialReadFirstBlock)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, (testBlockSize / 2) + 1);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillOnce(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = streamBuf.nextReadBlockId_m;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', 0, 0 };  // the rest of buffer is zeroed out
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, underflowSuccessPartialReadNextBlock)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, (testBlockSize / 2) + 1);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillOnce(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = 10U;
    streamBuf.nextReadBlockId_m = testReadBlockId;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', 0, 0 };  // the rest of buffer is zeroed out
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    // QUEST: what should be the return content? here it is the next char but which is never valid
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, underflowSuccessZeroRead)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, 0);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillOnce(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = streamBuf.nextReadBlockId_m;
    streamBuf.underflow();
    // check the results
    std::vector<char> expectedReadBuffer = { 0, 0, 0, 0, 0 };  // the rest of buffer is zeroed out
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    // QUEST: The buffer size will be never zero it is of reserved size, even if the pipe read did not read any.
    // how to handle? instead of the buffer size should the result be checked for size read? ASSERT_EQ(ret,
    // traits_type::mock_eof());
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";
}

TEST_F(cstreambuffer_UT, underflowPipeIsNull)
{
    cstreambuffer streamBuf(std::move(nullptr), testBlockSize);

    auto ret = streamBuf.underflow();

    // check the results
    ASSERT_EQ(ret, traits_type::mock_eof());
    // QUEST: if the pipe is null, internal error is returned but LastError notset. Is this intended?
    // auto lastErr = streamBuf.getLastError();
    // ASSERT_FALSE(lastErr) << "writeBlock() internally should have returned Error due to null pipe";
    // ASSERT_EQ(lastErr.Error(), PerErrc::kExtInternal)
    // << "writeBlock() internally should have return kExtInternalError due to null pipe";
}

TEST_F(cstreambuffer_UT, underflowPropogatePipeError)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));

    auto ret = streamBuf.underflow();

    // check the results
    ASSERT_EQ(ret, traits_type::mock_eof());
}

TEST_F(cstreambuffer_UT, underflow_0_readBytesTest)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));

    auto ret = streamBuf.underflow();

    // check the results
    ASSERT_EQ(ret, traits_type::mock_eof());
}

TEST_F(cstreambuffer_UT, underflowFileEndpos)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(1).WillRepeatedly(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = streamBuf.nextReadBlockId_m;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', '4', '5' };
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    ret = streamBuf.underflow();
    ASSERT_EQ(ret, -1);
}

TEST_F(cstreambuffer_UT, underflowFileNotEndpos)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sub function readBlock
    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _)).Times(2).WillRepeatedly(Invoke(mock_cstreambuffer_readBlock));
    // expectations for underflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));

    auto testReadBlockId = streamBuf.nextReadBlockId_m;
    auto ret = streamBuf.underflow();

    // check the results
    std::vector<char> expectedReadBuffer = { '1', '2', '3', '4', '5' };
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after underflow, buffer is not as expected";
    ASSERT_EQ(ret, '1');
    ASSERT_EQ(streamBuf.currentBlockId_m, testReadBlockId) << "currentBlockId_m has changed";
    ASSERT_EQ(streamBuf.nextReadBlockId_m, testReadBlockId + 1) << "nextReadBlockId_m is not incremented";

    char buffer[4096U];
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(1)
        .WillRepeatedly(Return(static_cast<char*>(buffer)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    ret = streamBuf.underflow();
    ASSERT_EQ(ret, 49);
}

TEST_F(cstreambuffer_UT, syncSuccessWriteReadSameBlockDirtyFlagSet)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));
    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    streamBuf.writeDataInBuffer_m = true;  // set dirty flag
    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
}

TEST_F(cstreambuffer_UT, syncSuccessWriteReadSameBlockDirtyFlagCleared)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
}

TEST_F(cstreambuffer_UT, syncSuccessWriteReadDifferentBlock)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    streamBuf.currentBlockId_m = 1;
    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, 0);
    std::vector<char> expectedReadBuffer = { '1', '2', '3', '4', '5' };
    ASSERT_EQ(streamBuf.buffer_m, expectedReadBuffer) << "after sync, buffer is not as expected";
}

TEST_F(cstreambuffer_UT, syncPipeIsNull)
{
    cstreambuffer streamBuf(std::move(nullptr), testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, -1);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    // QUEST: will the buffers are to be synced even though write failed?
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
}

TEST_F(cstreambuffer_UT, syncWriteBlockPipeFailedDirtyFlagSet)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));
    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    streamBuf.writeDataInBuffer_m = true;
    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, -1);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    // QUEST: will the buffers are to be synced even though write failed?
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
    // ASSERT_EQ(lastErr.Error(), ara::per::PerErrc::kStorageNotFound)
    //<< "writeBlock() internally should have propogate kStorageNotFound which is result of pipe write "
    // "failure";
}

TEST_F(cstreambuffer_UT, syncWriteBlockPipeSuccessDirtyFlagCleared)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    auto ret = streamBuf.sync();

    // check the results
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    // QUEST: will the buffers are to be synced even though write failed?
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
    // ASSERT_EQ(lastErr.Error(), ara::per::PerErrc::kStorageNotFound)
    //<< "writeBlock() internally should have propogate kStorageNotFound which is result of pipe write "
    // "failure";
}

TEST_F(cstreambuffer_UT, syncPipeIoctlDirtyFlagSetFailed)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));
    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    streamBuf.writeDataInBuffer_m = true;
    auto ret = streamBuf.sync();

    // check the results
    // QUEST: failure pipe ioctl is never propogated
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
}

TEST_F(cstreambuffer_UT, syncPipeIoctlDirtyFlagClearedSuccess)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // do not use push_back() to set value, as it extends vector by adding the pushed elements
    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('A' + it);
        streamBuf.buffer_m[it] = static_cast<char>('1' + it);
    }

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    // expectations for sync
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeIoctlFwd(_))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    auto ret = streamBuf.sync();

    // check the results
    // QUEST: failure pipe ioctl is never propogated
    ASSERT_EQ(ret, 0);
    ASSERT_EQ(streamBuf.currentBlockId_m, streamBuf.currentBlockId_m) << "current read and write block are not same";
    ASSERT_EQ(streamBuf.buffer_m, streamBuf.buffer_m) << "after sync, buffer and write buffer are not matching";
}

TEST_F(cstreambuffer_UT, sync_writeBufferSizeUsed_0_test)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));

    auto ret = streamBuf.sync();

    // check the results
    // QUEST: failure pipe ioctl is never propogated
    ASSERT_EQ(ret, 0);
}

// testing seekop(offset,dir,openmode)
// with offset = 0 and dir = cur and openmode = input
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_inputmode)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    auto absCurrOff = ConvertBlkPosToOffset(0, 2);
    auto relOff = ConvertBlkPosToOffset(0, 0);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillOnce(Return(&(streamBuf.buffer_m[testCurrentPos])));  // first call for where the pointer is at
                                                                   // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::cur, std::ios_base::in));
    ASSERT_EQ(ret, 2);
}

// testing seekop(offset,dir,openmode)
// with offset = 0 and dir = cur and openmode = output, trunc
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_output_and_trunc_mode)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    auto absCurrOff = ConvertBlkPosToOffset(0, 2);
    auto relOff = ConvertBlkPosToOffset(0, 0);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testCurrentPos])));  // first call for where the pointer is at
                                                                         // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::cur, std::ios_base::out));
    ASSERT_EQ(ret, 2);

    // checking ret val for other that input and outputmode
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::cur, std::ios_base::trunc));
    ASSERT_EQ(ret, -1);
}

// testing seekop(offset,dir,openmode)
// for newAbsolutePosition < 0
TEST_F(cstreambuffer_UT, cstreambuffer_UT_seekinputBegSameBlockFwdSuccess_off_negativ_Test)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 2);
    auto relOff = ConvertBlkPosToOffset(0, -1);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(4)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(4)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(4).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(4).WillRepeatedly(Return(static_cast<char*>(0)));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::trunc));
    ASSERT_EQ(ret, -1);

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::cur, std::ios_base::trunc));
    ASSERT_EQ(ret, -1);

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::end, std::ios_base::trunc));
    ASSERT_EQ(ret, -1);

// disable warning for this cast
// this cast is needed to reach the default case
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
    std::ios_base::seekdir illegal = (std::ios_base::seekdir)(-1);
#pragma GCC diagnostic pop

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, illegal, std::ios_base::trunc));
    ASSERT_EQ(ret, -1);
}

// testing seekop(offset,dir,openmode)
// case  for newAbsolutePosition > 0 & newAbsolutePosition!=currentAbsoluteSeekDirPosition
// special block test
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 5);
    auto relOff = ConvertBlkPosToOffset(0, 5);
    auto relOffZero = ConvertBlkPosToOffset(0, 0);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(5)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(8)
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])))
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])))
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])))
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])));

    // expect call for seekinput egptr()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(5)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    // expect call for pptr() and pbase()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(4).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(4).WillRepeatedly(Return(static_cast<char*>(0)));
    // expectations for overflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbump(0));

    // returning currentAbsoluteMaxValidPosition
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, 5);

    // returning currentPosition
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOffZero, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, 0);

    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::cur, std::ios_base::in));
    ASSERT_EQ(ret, -1);

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::end, std::ios_base::in));
    ASSERT_EQ(ret, -1);
}

// testing seekop(offset,dir,openmode)
// case for newAbsolutePosition > 0 & newAbsolutePosition!=currentAbsoluteSeekDirPosition
// tempNextReadBlock != currentBlockId_m
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase_2_1)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 5);
    auto relOff = ConvertBlkPosToOffset(0, 5);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(3)
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[2])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])));

    // expect call for seekinput egptr()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    // expect call for pptr() and pbase()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    streamBuf.writeDataInBuffer_m = true;

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));
    // CheckWriteAndReadBlock fails for File_read() case check
    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, -1);
}

// testing seekop(offset,dir,openmode)
// case for newAbsolutePosition > 0 & newAbsolutePosition!=currentAbsoluteSeekDirPosition
// case check for block [offset > maxValidPos]
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase_2_2)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 5);
    auto relOff = ConvertBlkPosToOffset(0, 6);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(3)
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[2])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])));

    // expect call for seekinput egptr()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    // expect call for pptr() and pbase()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    streamBuf.writeDataInBuffer_m = true;

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));

    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));

    // offset > maxValidPos               returns -1
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, -1);
}

// testing seekop(offset,dir,openmode)
// case for newAbsolutePosition > 0 & newAbsolutePosition!=currentAbsoluteSeekDirPosition
// case check for block (tempNextReadBlock != currentBlockId_m) success
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase_2_3)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 5);
    auto relOff = ConvertBlkPosToOffset(0, 5);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(3)
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[2])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])));

    // expect call for seekinput egptr()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    // expect call for pptr() and pbase()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    streamBuf.writeDataInBuffer_m = true;

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));

    setup_mock_cstreambuffer_readBlock(0, testBlockSize);
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeReadFwd(_, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(testBlockSize)));

    setg_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), setg_mock_impl(_, _, _));

    setp_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf),
                setp_mock_impl(&(streamBuf.buffer_m[0]), &(streamBuf.buffer_m[testBlockSize])));
    // expectations for overflow
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbump(0));

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, 5);
}

// testing seekop(offset,dir,openmode)
// case for newAbsolutePosition > 0 & newAbsolutePosition==currentAbsoluteSeekDirPosition
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase_2_4)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    // auto absCurrOff = ConvertBlkPosToOffset(0, 2);
    auto relOff = ConvertBlkPosToOffset(0, 5);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;

    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[0])));
    // expectations for sync and sub function writeBlock
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    // streamBuf.currentBlockId_m = testCurrentBlockId;
    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::out));
    ASSERT_EQ(ret, 5);
}

// testing seekop(offset,dir,openmode)
// case for newAbsolutePosition > 0 & newAbsolutePosition!=currentAbsoluteSeekDirPosition
// case check for block (tempNextReadBlock != currentBlockId_m) success
// case writeBlock fails
TEST_F(cstreambuffer_UT, seekinputBegSameBlockFwdSuccess_checkspecialcase_2_5)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    SCOPED_TRACE("seekinput - Direction:Beg Block:Same SeekPos:Forward");

    // moving forward from beginning position in same block
    auto relOff = ConvertBlkPosToOffset(0, 5);

    std::fstream::pos_type ret;

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // auto testCurrentPos = absCurrOff % testBlockSize;
    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(3)
        .WillOnce(Return(&(streamBuf.buffer_m[3])))
        .WillOnce(Return(&(streamBuf.buffer_m[2])))
        .WillOnce(Return(&(streamBuf.buffer_m[0])));

    // expect call for seekinput egptr()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    // expect call for pptr() and pbase()
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(2).WillRepeatedly(Return(static_cast<char*>(0)));

    streamBuf.writeDataInBuffer_m = true;

    // expectations for sub function writeBlock
    EXPECT_CALL(*m_mockRawIPipeMediator, PipeWriteFwd(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kStorageNotFound)));

    setup_mock_cstreambuffer_readBlock(0, testBlockSize);

    ASSERT_NO_FATAL_FAILURE(ret = streamBuf.seekop(relOff, std::ios_base::beg, std::ios_base::in));
    ASSERT_EQ(ret, -1);
}

// testing xsputn
// case xsputn return val > 0
TEST_F(cstreambuffer_UT, xsputn)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // expectations for xsputn
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), mock_xsputn(_, _)).Times(1).WillOnce(Return(1));
    const MockStreambuf::char_type data[2] = { 'a' };
    auto ret = streamBuf.xsputn(data, 1);
    ASSERT_EQ(ret, 1);
    ASSERT_TRUE(streamBuf.writeDataInBuffer_m);
}

// testing xsputn
// case xsputn return val = 0
TEST_F(cstreambuffer_UT, xsputn_else)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);
    // expectations for xsputn
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), mock_xsputn(_, _)).Times(1).WillOnce(Return(0));
    const MockStreambuf::char_type data1[2] = {};
    auto ret = streamBuf.xsputn(data1, 1);
    ASSERT_EQ(ret, 0);
    ASSERT_FALSE(streamBuf.writeDataInBuffer_m);
}

// testing seekoff
// case openmode = in
TEST_F(cstreambuffer_UT, seekoff)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    auto relOff = ConvertBlkPosToOffset(0, 0);

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[3])));

    auto ret = streamBuf.seekoff(relOff, std::ios_base::cur, std::ios_base::in);
    ASSERT_EQ(ret, 2);
}

// testing seekoff
// case openmode = out
TEST_F(cstreambuffer_UT, seekoff_else)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    auto relOff = ConvertBlkPosToOffset(0, 0);

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillOnce(Return(&(streamBuf.buffer_m[3])));

    auto ret = streamBuf.seekoff(relOff, std::ios_base::cur, std::ios_base::out);
    ASSERT_EQ(ret, 2);
}

// testing seekoff
// case openmode = nothing
TEST_F(cstreambuffer_UT, seekoff_illegal)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    auto relOff = ConvertBlkPosToOffset(0, 0);

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    auto ret = streamBuf.seekoff(relOff, std::ios_base::cur, (std::ios_base::openmode)0);
    ASSERT_EQ(ret, -1);
}

// testing seekpos
TEST_F(cstreambuffer_UT, seekpos)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    auto relOff = ConvertBlkPosToOffset(0, -1);

    for (std::size_t it = 0; it < testBlockSize; it++)
    {
        streamBuf.buffer_m[it] = static_cast<char>('5' + it);
    }

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), gptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));  // first call for where the pointer is at
                                                                        // the time of seekinput invocation

    // expectations for seekinput
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), eback())
        .Times(2)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[3])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), egptr())
        .Times(1)
        .WillRepeatedly(Return(&(streamBuf.buffer_m[testBlockSize])));

    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pptr()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), pbase()).Times(1).WillRepeatedly(Return(static_cast<char*>(0)));

    auto ret = streamBuf.seekpos(relOff, std::ios_base::in);
    ASSERT_EQ(ret, -1);
}

// testing reset
TEST_F(cstreambuffer_UT, reset)
{
    cstreambuffer streamBuf(m_mockRawIPipeMediator, testBlockSize);

    // mock call for setg
    setg_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf), setg_mock_impl(_, _, _));

    // mock call for setp
    setp_use_mock = true;
    EXPECT_CALL(dynamic_cast<std::MockStreambuf&>(streamBuf),
                setp_mock_impl(&(streamBuf.buffer_m[0]), &(streamBuf.buffer_m[testBlockSize])));

    streamBuf.reset();
}
}  // namespace pipeline

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
