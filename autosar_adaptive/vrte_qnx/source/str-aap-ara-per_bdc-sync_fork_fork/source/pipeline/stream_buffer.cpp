/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/stream_buffer.h"

#include "utils/checked_arithmetic.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"

#include "ara/per/per_error_domain.h"

#include <cstddef>
#include <iostream>
#include <limits>

using utils::GlobalConstants;

using namespace std;
using ara::per::PerErrc;

namespace pipeline
{

/**
 * The std::streambuf is a mechanism enables to provide a uniform access to any type of entity which can accept and give
 * data, this could be a memory or serial device or network. This works by providing buffer for write and read and
 * defined hook functions. This is then used by fstream to make access to entity and as a result any such entity can be
 * treated as file
 *
 * **WRITE**:
 * When a write operation is triggered then the fstream puts the data into allocated write buffer.
 * When the write buffer is full (tracked by pbase(), pptr() and epptr()), then the overflow() is triggered.
 * The overflow() is overridden to define the way to put data into entity. The data in the buffer then can be
 * transferred into the entity
 *
 * **READ**:
 * When a read operation is triggered then the fstream tries to get the data from allocated read buffer.
 * When the read buffer is read through (tracked by eback(), gptr() and egptr()), then the underflow() is triggered.
 * The underflow() is overridden to define way to get data from entity. The data from the entity then can be put into
 * the read buffer
 */

/*
 *@Brief Constructor for cstreambuffer
 *@param pipe       unique ptr to the pipe which has connected function blocks
 *@param block_size size of internal buffer to be created
 */
cstreambuffer::cstreambuffer(IPipeMediator* pipeMediator, std::size_t block_size)
    : std::streambuf {}
    , m_pipeMediator(std::move(pipeMediator))
    , buffer_m(block_size)
    , currentBlockId_m(0)
    , nextReadBlockId_m(0)
    , blockSize_m(block_size)
    , writeDataInBuffer_m(false)
    , initialFlag_m(true)
    , fileSize_m(0)
{
    CHRONO_MEASUREMENT;
    // Using single block buffer for both read and write, we can minimize access to actual memory
    // Set the buffer pointers: Get buffer -> "Full", Put Buffer -> "Empty"
    char* basePtr { &buffer_m.front() };
    char* endPtr { &buffer_m[blockSize_m] };

    setg(endPtr, endPtr, endPtr);  // Get buffer -> "Full"
    setp(basePtr, endPtr);         // Put Buffer -> "Empty"

    /**
     * buffer_m - profile
     *  WRITE              BUFFER      READ
     *  pbase(), pptr() -> +----+
     *                     |    |
     *                     |    |
     *  epptr() ->         +----+ <- eback(), gptr(), egptr()
     *
     * write buffer is ready to receive data
     * read buffer is full, so data has to be read from entity on first read operation
     */
}

/*
 *@Brief Reset the buffer to initial state
 */
void
cstreambuffer::reset()
{
    CHRONO_MEASUREMENT;
    currentBlockId_m = 0U;
    nextReadBlockId_m = 0U;
    writeDataInBuffer_m = false;
    initialFlag_m = true;
    fileSize_m = 0U;

    char* basePtr { &buffer_m.front() };
    char* endPtr { &buffer_m[blockSize_m] };

    setg(endPtr, endPtr, endPtr);  // Get buffer -> "Full"
    setp(basePtr, endPtr);         // Put Buffer -> "Empty"
}

/*
 *@Brief overrides overflow method of std streambuf, to write data block via pipe
 *@param c       char which arrived when the provided buffer is full
 *@return char which arrived or eof in case of failure
 */
streambuf::int_type
cstreambuffer::overflow(int_type c)
{
    CHRONO_MEASUREMENT;

    if ((c < static_cast<int_type>(std::numeric_limits<unsigned char>::min())) ||
        (static_cast<int_type>(std::numeric_limits<unsigned char>::max()) < c))
    {
        ARA_PER_LOG_ERROR() << "c is overflow. c:" << std::to_string(c) << "')";
        return traits_type::eof();
    }

    std::streambuf::int_type retVal;
    ARA_PER_LOG_VERBOSE() << "('" << static_cast<unsigned char>(c) << "')";

    // associated write buffer is now full, Write out the buffer
    // note that the buffer_m in its entirety is written and not partially based on pbase(), pptr() and epptr()
    // so ensure that the content of buffer_m is consistent across various read, write and seek opertaion
    auto araResult { writeBlock() };

    if (araResult)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        currentBlockId_m++;
        initialFlag_m = false;

        // Reset buffer pointers
        char* basePtr { &buffer_m.front() };
        setp(basePtr, &buffer_m[blockSize_m]);
        // adjust the read buffer accordingly
        // only the character which has overflowed is reliable hence not setting the egptr() to end
        setg(basePtr, &buffer_m[1U], &buffer_m[1U]);

        // do not loose the character which has caused the overflow
        buffer_m[0U] = traits_type::to_char_type(c);

        retVal = c;

        // Re-position the put & get pointer
        pbump(1);

        /**
         * buffer_m - profile
         *  WRITE      BUFFER      READ
         *  pbase() -> +----+ <- eback()
         *  pptr()  -> |    | <- gptr(), egptr()
         *             |    |
         *  epptr() -> +----+
         */
    }
    else
    {
        retVal = traits_type::eof();
    }

    return retVal;
}

/*
 *@Brief overrides underflow method of std streambuf, to read data block via pipe
 *@details  single buffer is used to maintain the data for both put and get pointer
 *          check and saves the data if necessary before reading in next block
 *@return the first char which was read from block or eof in case of failure
 */
streambuf::int_type
// coverity[autosar_cpp14_a0_1_3_violation] Not currently used, but may be used in the future
cstreambuffer::underflow()
{
    CHRONO_MEASUREMENT;
    streambuf::int_type retVal;

    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    if ((!initialFlag_m) && ((egptr() - eback()) < GlobalConstants::DRIVER_BLOCK_SIZE))
    {
        retVal = traits_type::eof();
        return retVal;
    }

    // read the next block from the pipeline, update the nextReadBlockId_m afterwards
    // but before reading if a write operation has occured then write the block to save the data
    auto araResult { CheckWriteAndReadBlock(nextReadBlockId_m, buffer_m) };
    if (araResult)
    {
        auto readBytes { araResult.Value() };

        currentBlockId_m = nextReadBlockId_m;
        nextReadBlockId_m++;

        // Reset buffer pointers
        char* basePtr { &buffer_m.front() };

        setg(basePtr, basePtr, &buffer_m[readBytes]);
        // adjust the write buffer accordingly
        // set the write pointer next to the position in buffer_m after read bytes till end of buffer
        // since write operation should come at the end and should not overwrite and thus corrupting the read data
        // in case read followed by write has occured. Then on overflow the entire block is written and the datas are
        // intact
        setp(&buffer_m[readBytes], &buffer_m[blockSize_m]);
        // in the case where entire block is read the pptr() and epptr() should point to end
        // since setp does not check if pptr() is greater than epptr(), it will then cause overflow which will be
        // followed by a crash

        /**
         * buffer_m - profile
         *  WRITE              BUFFER      READ
         *                     +----+ <- gptr(), eback()
         *  pbase(), pptr() -> |    | <- egptr() (assume it has read x bytes till this point)
         *  epptr() ->         +----+
         *
         * in case of blockSize_m bytes read - pbase(), pptr() and epptr() all should point to end buffer
         */

        initialFlag_m = false;

        retVal = (readBytes == 0U) ? traits_type::eof() : traits_type::to_int_type(*gptr());
    }
    else
    {
        retVal = traits_type::eof();
    }

    return retVal;
}

/*
 *@Brief overrides sync method of std streambuf, to write data in buffer to block via pipe
 *@return 0 for success and -1 for failure
 */
int
// coverity[autosar_cpp14_a0_1_3_violation] Not currently used, but may be used in the future
cstreambuffer::sync()
{
    CHRONO_MEASUREMENT;
    int retVal { 0 };
    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    std::ptrdiff_t writeBufferSizeUsed { pptr() - pbase() };

    ara::core::Result<uint32_t> araResult { ara::core::Result<uint32_t>::FromValue(0U) };

    // Write blocks even if the write buffer is empty, because the read buffer might not be empty if we read some data
    araResult = writeBlock();
    if (!araResult)
    {
        retVal = -1;
    }

    // Reset read buffer pointers
    char* basePtr { &buffer_m.front() };
    char* startPtr { &buffer_m[static_cast<size_t>(writeBufferSizeUsed)] };
    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    char* endPtr { &buffer_m[static_cast<size_t>(std::max(writeBufferSizeUsed, egptr() - eback()))] };

    setg(basePtr, startPtr, endPtr);

    /**
         * buffer_m - profile
         *  WRITE      BUFFER      READ
         *  pbase() -> +----+ <- eback()
         *  pptr()  -> |    | <- gptr(), egptr()
         *  epptr() -> +----+
         */

    if (m_pipeMediator)
    {
        m_pipeMediator->PipeIoctlFwd(PipeIoctl::SYNC);
    }
    else
    {
        return -1;
    }

    return retVal;
}

/*
 *@Brief common seek operation for cstreambuffer which computes the current position of get area or put area
 *@details if seek involves moving to new block check the write flag if a write operation is performed and save
 *         it to the block before reading the next block and syncronizes the get and put pointers accordingly
 *@param off    offset value in relative to dir parameter
 *@param dir    position where to be seeked from beginning, current or end
 *@param which  operation to be done on get or put area
 *@return absolute stream position or -1 in case of failure
 */
// RULECHECKER_comment(1, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
std::streambuf::pos_type
cstreambuffer::seekop(off_type off, std::ios_base::seekdir dir, std::ios_base::openmode which)
{
    CHRONO_MEASUREMENT;

    auto sumSizeResult { utils::CheckedArithmetic<uint64_t>::multiply(currentBlockId_m, blockSize_m) };
    if (!sumSizeResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "multiply over flow. currentBlockId_m:" << currentBlockId_m
                            << "blockSize_m:" << blockSize_m;
        return streambuf::pos_type(-1);
    }
    streambuf::pos_type currentAbsoluteSeekDirPosition { static_cast<streambuf::pos_type>(sumSizeResult.Value()) };

    if (which & std::ios_base::in)
    {
        // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
        currentAbsoluteSeekDirPosition += gptr() - eback();  // current position of get (valid data that can be read)
    }
    else if (which & std::ios_base::out)
    {
        // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
        currentAbsoluteSeekDirPosition += pptr() - pbase();  // current position of put (valid free position to write data into)
    }
    else
    {
        currentAbsoluteSeekDirPosition = streambuf::pos_type(-1);  // will not happen
    }

    // tell() intenally calls seek() with seek direction as current and offset as 0
    if ((dir == std::ios_base::cur) && (off == 0))
    {
        return currentAbsoluteSeekDirPosition;
    }

    // we are unaware at the moment which is the last operation which could be read or write, we are calculating
    // furthest pointer and calculating absolute max position containing valid data based on it. If the seek is
    // within the limit, then the buffer_m has the latest valid data. If not read have to be performed
    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    size_t restBufferMaxSize { static_cast<size_t>(std::max(egptr() - eback(), pptr() - pbase())) };
    auto addResult { utils::CheckedArithmetic<uint64_t>::add(sumSizeResult.Value(), restBufferMaxSize) };
    if (!addResult.HasValue())
    {
        ARA_PER_LOG_ERROR() << "add over flow. sumSizeResult:" << sumSizeResult.Value()
                            << "restBufferMaxSize:" << restBufferMaxSize;
        return streambuf::pos_type(-1);
    }
    streambuf::pos_type currentAbsoluteMaxValidPosition { static_cast<streambuf::pos_type>(addResult.Value()) };
    streambuf::pos_type newAbsolutePosition { -1 };

    switch (dir)
    {
        case std::ios_base::beg:
        {
            if (off >= 0)
            {
                newAbsolutePosition = off;
            }
            break;
        }
        case std::ios_base::cur:
        {
            if ((currentAbsoluteSeekDirPosition + off) >= 0)
            {
                newAbsolutePosition = currentAbsoluteSeekDirPosition + off;
            }
            break;
        }
        case std::ios_base::end:
        {
            if (off <= 0)
            {
                newAbsolutePosition = static_cast<streambuf::pos_type>(m_pipeMediator->GetFileContentSize()) - off;
            }
            break;
        }

        default:
            break;
    }

    // invalid absolute position
    if (newAbsolutePosition < 0)
    {
        return streambuf::pos_type(-1);
    }

    if (currentAbsoluteSeekDirPosition != newAbsolutePosition)
    {
        // calculate Block and offset to seek into
        size_t tempNextReadBlock { static_cast<size_t>(newAbsolutePosition) / blockSize_m };
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        auto offset { newAbsolutePosition - streambuf::pos_type(tempNextReadBlock * blockSize_m) };
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        auto maxValidPos { currentAbsoluteMaxValidPosition - streambuf::pos_type(tempNextReadBlock * blockSize_m) };
        /* RULECHECKER_comment(1, 1, check_enum_usage, "Exception for BitmaskType.", false) */
        if ((which & std::ios_base::in) && (currentAbsoluteMaxValidPosition == newAbsolutePosition) &&
            (static_cast<size_t>(currentAbsoluteMaxValidPosition) % blockSize_m == 0U) && (gptr() == egptr()))
        {
            // this is a special case we need for read operation
            // here the new position is after the current position and the read buffer is full
            // the next read operation will automatically trigger a underflow() filling up the buffer_m required data
            // on the other hand if we read in the block, instead of a read opeartion a write operation occurs after
            // this then the buffer_m will be overwritten with some invalid data
            nextReadBlockId_m = tempNextReadBlock;
            return currentAbsoluteMaxValidPosition;
        }
        // when the block is a different block or within the same block a offset which is greater than current operation
        // is requested then it does not have the content and hence read the block from memory.
        if ((tempNextReadBlock != currentBlockId_m) || (offset > maxValidPos))
        {
            auto readResult { CheckWriteAndReadBlock(tempNextReadBlock, buffer_m) };

            if (!readResult)
            {
                ARA_PER_LOG_ERROR() << "readBlock failed for block: " << tempNextReadBlock;
                return streambuf::pos_type(-1);
            }
            else
            {
                initialFlag_m = false;
                maxValidPos = static_cast<streambuf::pos_type>(readResult.Value());
            }
        }

        if (offset > maxValidPos)
        {
            ARA_PER_LOG_ERROR() << "seeked offset:" << offset << "exceeds in the block:" << tempNextReadBlock
                                << "which is of size:" << maxValidPos;
            return streambuf::pos_type(-1);
        }

        // Update block book-kepping
        currentBlockId_m = tempNextReadBlock;
        nextReadBlockId_m = tempNextReadBlock + 1U;

        // reset buffer pointers
        char* basePtr { &buffer_m.front() };
        char* endPtr { &buffer_m[static_cast<size_t>(maxValidPos)] };

        // Re-position the put & get pointer
        setg(basePtr, &buffer_m[static_cast<size_t>(offset)], endPtr);
        setp(basePtr, &buffer_m[blockSize_m]);
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        pbump(static_cast<int>(offset));

        /**
         * buffer_m - profile
         *  WRITE      BUFFER      READ
         *  pbase() -> +----+ <- eback()
         *  pptr()  -> |    | <- gptr()
         *             |    | <- egptr() (assume it has read x bytes till this point)
         *  epptr() -> +----+
         */
    }

    // Note: At this point if we reached due to currentAbsolutePosition == newAbsolutePosition
    // Then it is not required for the get and put pointers are pointing to same place, if there was a
    // read or write operation not spanning the blockSize_m then the pointers are pointing at different positions
    // This is the reason we return the newAbsolutePosition
    return newAbsolutePosition;
}

/*
 *@Brief overrides seekoff method of std streambuf, to write data block via pipe
 *@details forwards to the common function seekop()
 *@param off    offset value in relative to dir parameter
 *@param dir    position where to be seeked from beginning, current or end
 *@param which  operation to be done on get or put area
 *@return absolute stream position or -1 in case of failure
 */
streambuf::pos_type
cstreambuffer::seekoff(off_type off, std::ios_base::seekdir dir, std::ios_base::openmode which)
{
    CHRONO_MEASUREMENT;
    streambuf::pos_type retValue { -1 };

    if (which & std::ios_base::in)
    {
        retValue = seekop(off, dir, std::ios_base::in);
    }
    else if (which & std::ios_base::out)
    {
        retValue = seekop(off, dir, std::ios_base::out);
    }

    return retValue;
}

/*
 *@Brief overrides seekpos method of std streambuf, to write data block via pipe
 *@details forwards to the common function seekop()
 *@param pos    absolute position for the pointers to be set
 *@param which  operation to be done on get or put area
 *@return absolute stream position or -1 in case of failure
 */
streambuf::pos_type
// coverity[autosar_cpp14_a0_1_3_violation] Not currently used, but may be used in the future
cstreambuffer::seekpos(pos_type pos, std::ios_base::openmode which)
{
    CHRONO_MEASUREMENT;
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    ARA_PER_LOG_INFO() << "Position:" << std::streamoff(pos) << " Which:" << which;
    return seekoff(pos, std::ios_base::beg, which);
}

/*
 *@Brief reads the data block via pipe
 *@param id     id of block no to read the data from
 *@param buf    buffer to read data into
 *@return result with no of bytes read in case of success and error from pipe in case of failure
 */
ara::core::Result<uint32_t>
cstreambuffer::readBlock(std::size_t id, ara::core::Vector<char>& buf)
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<uint32_t>::FromValue(0U) };

    ARA_PER_LOG_INFO() << "blockId:" << id;

    buf.clear();

    if (m_pipeMediator)
    {
        if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < id)
        {
            ARA_PER_LOG_ERROR() << "id overflow. id:" << id;
            return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
        }
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
        result = m_pipeMediator->PipeReadFwd(reinterpret_cast<uint8_t*>(&buf.front()), static_cast<uint32_t>(id));
    }
    else
    {

        return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
    }
    if (result)
    {
        buf.assign(buf.begin(), std::next(buf.begin(), static_cast<int>(result.Value())));
        ARA_PER_LOG_INFO() << "buf size:" << buf.size();
    }
    return result;
}

/*
 *@Brief writes the data block via pipe
 *@details writes the valid data from both get & put area and clears out the write operation tracking flag
 *@return result with no of bytes written in case of success and error from pipe in case of failure
 */
ara::core::Result<uint32_t>
cstreambuffer::writeBlock()
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<uint32_t>::FromValue(0U) };
    // write not just the put pointer but the available biggest valid block
    // case in point a block is read and seeking put to particular position few bytes are changed
    // but now the entire modified block needs to be written
    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    std::ptrdiff_t bufferUsedSize { std::max(pptr() - pbase(), egptr() - eback()) };

    ARA_PER_LOG_INFO() << "current blockId:" << currentBlockId_m;

    if (bufferUsedSize > 0)
    {
        if (m_pipeMediator)
        {
            if (static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) < currentBlockId_m)
            {
                ARA_PER_LOG_ERROR() << "currentBlockId_m overflow. currentBlockId_m:" << currentBlockId_m;
                return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
            if (static_cast<int64_t>(std::numeric_limits<uint32_t>::max()) < bufferUsedSize)
            {
                ARA_PER_LOG_ERROR() << "bufferUsedSize overflow. bufferUsedSize:" << bufferUsedSize;
                return ara::core::Result<uint32_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
            }
            // RULECHECKER_comment(1, 1, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
            result = m_pipeMediator->PipeWriteFwd(reinterpret_cast<uint8_t*>(&buffer_m.front()),
                                                  static_cast<uint32_t>(currentBlockId_m),
                                                  static_cast<uint32_t>(bufferUsedSize));

            // reset the flag since the data in buffer is written to block
            writeDataInBuffer_m = false;
        }
        else
        {
            return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
        }
    }
    return result;
}

/*
 *@Brief writes the data block before reading in a new block
 *@details  check the write operation tracking flag and writes the data into block if set
 *          reads the requested block
 *@return result with no of bytes read in case of success and error from pipe in case of failure
 */
ara::core::Result<uint32_t>
cstreambuffer::CheckWriteAndReadBlock(std::size_t id, ara::core::Vector<char>& buf)
{
    CHRONO_MEASUREMENT;
    // check if write data is in buffer and yet to be written, if so write the block before reading
    if (writeDataInBuffer_m)
    {
        auto writeResult { writeBlock() };
        if (!writeResult)
        {
            ARA_PER_LOG_ERROR() << "write failed for block:" << currentBlockId_m;
            return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
        }
    }

    auto readResult { readBlock(id, buf) };
    return readResult;
}

/*
 *@Brief overrides xsputn method of std streambuf, to identify write operation was performed
 *@details  whenever a write operation is performed this overrided function is invoked
 *          and the write operation flag is set for tracking
 *@return number of character written
 */
std::streamsize
cstreambuffer::xsputn(const char_type* putdata, std::streamsize count)
{
    CHRONO_MEASUREMENT;
    // invoke the default implementaion from base class
    auto retVal { std::streambuf::xsputn(putdata, count) };
    if (retVal > 0)
    {
        // a write operation occured, mark the flag
        writeDataInBuffer_m = true;
    }
    return retVal;
}

bool
cstreambuffer::hasWriteDataInBuffer() const noexcept
{
    CHRONO_MEASUREMENT;
    return writeDataInBuffer_m;
}

size_t
cstreambuffer::getBufferLength() const noexcept
{
    CHRONO_MEASUREMENT;
    // Return the length of the content in the buffer by subtracting the start of the buffer from the end of the buffer
    // coverity[autosar_cpp14_m5_0_15_violation] Pointers are protected and part of the c++ functionality. This manipulation is not risk prone.
    return static_cast<size_t>(egptr() - eback());
}

uint64_t
cstreambuffer::getCurrentBlockId() const noexcept
{
    CHRONO_MEASUREMENT;
    return currentBlockId_m;
}

}  // namespace pipeline
