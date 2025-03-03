/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/blk2io.h"

#include "utils/chrono_measurement.h"
#include "utils/common.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include "ara/per/per_error_domain.h"

#include <ara/core/pmr/memory_resource.h>

#include <cstdio>
#include <cstring>

using ara::core::Byte;
using ara::core::Result;
using ara::core::Vector;

using ara::per::PerErrc;
using utils::GlobalConstants;

namespace pipeline
{

CBlk2Io::CBlk2Io(ara::core::StringView filePath,
                 const utils::ExtnOpenMode& openMode,
                 const ara::core::pmr::polymorphic_allocator<void>& alloc)
    : ara::per::ReadWriteAccessor {}
    , CIPipe {}
    , IPipeMediator {}
    , m_alloc { alloc }
    , myStream(nullptr)
    , myStreambuffer(nullptr)
    , m_openMode(openMode)
    , m_masterFilePath { m_alloc }
    , m_nextPipeError(PerErrc::kExtInternal)
    , m_recovery(false)
{
    CHRONO_MEASUREMENT;

    m_masterFilePath = utils::pmr::String { filePath, m_alloc };
    m_masterFilePath += utils::PerElementHelper::fileSep;
    m_masterFilePath += utils::PerElementHelper::masterFileName;

    myStreambuffer = std::make_unique<cstreambuffer>(dynamic_cast<IPipeMediator*>(this));
    myStream = std::make_unique<std::iostream>(myStreambuffer.get());
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
CBlk2Io::~CBlk2Io()
{
    CHRONO_MEASUREMENT;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
// coverity[autosar_cpp14_a8_4_11_violation] Because changing to raw pointers affects the design of other derived classes.
CBlk2Io::connectDriver(std::shared_ptr<CIDriver> driver)
{
    (void)driver;
    CHRONO_MEASUREMENT;

    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint32_t>
CBlk2Io::read(uint8_t* block, uint32_t blockId, CheckValidity checkValidity)
{
    (void)block;
    (void)blockId;
    (void)checkValidity;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint32_t>
CBlk2Io::recover(uint8_t* block, uint32_t blockId)
{
    (void)block;
    (void)blockId;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint32_t>
CBlk2Io::write(uint8_t* block, uint32_t blockId, uint32_t datasize, CheckValidity checkValidity)
{
    (void)block;
    (void)blockId;
    (void)datasize;
    (void)checkValidity;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::seek_p(const uint32_t blockId)
{
    (void)blockId;
    CHRONO_MEASUREMENT;

    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint32_t>
CBlk2Io::tell_p()
{
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::ioctl(PipeIoctl cmd, void* args)
{
    CHRONO_MEASUREMENT;

    Result<void> result { Result<void>::FromError(PerErrc::kExtInternal) };

    // has to be called in any case
    if (cmd == PipeIoctl::RESET)
    {
        myStream->clear();
        myStreambuffer->reset();
    }

    // there is another pipe to call
    if (m_next)
    {
        result = m_next->ioctl(cmd, args);
    }

    if (!result)
    {
        m_nextPipeError.EmplaceError(result.Error());
    }
    else
    {
        m_nextPipeError.EmplaceValue(0);
    }

    return result;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    CHRONO_MEASUREMENT;

    m_next = std::move(pipe);
    return ara::core::Result<void>::FromValue();
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::WriteText(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;

    return Write(s.data(), static_cast<std::streamsize>(s.size()), "CBlk2Io::WriteText-");
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::WriteBinary(ara::core::Span<const ara::core::Byte> b) noexcept
{
    CHRONO_MEASUREMENT;

    // RULECHECKER_comment(2, 2, check_reinterpret_cast_extended, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    // RULECHECKER_comment(1, 2, check_reinterpret_cast, "Implementations that don't use cast affect memory usage and performance degradation.", true)
    return Write(
        reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size()), "CBlk2Io::WriteBinary-");
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::per::ReadWriteAccessor&
CBlk2Io::operator<<(ara::core::StringView string) noexcept
{
    CHRONO_MEASUREMENT;
    Write(string.data(), static_cast<std::streamsize>(string.size()), "CBlk2Io::operator<<-");
    return *this;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::SyncToFile() noexcept
{
    CHRONO_MEASUREMENT;

    return SyncToFileImpl(CheckValidity::ENABLE);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::SyncToFileImpl(CheckValidity checkValidity) noexcept
{
    CHRONO_MEASUREMENT;

    // Skip validity checks for syncing the file
    m_checkValidity = checkValidity;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto syncResult { ara::core::Result<void>::FromValue() };
    auto syncRet { myStream->sync() };
    if (syncRet == -1)
    {
        ARA_PER_LOG_ERROR() << "sync failed";
        syncResult.EmplaceError(PerErrc::kPhysicalStorageFailure);
    }

    // Set the validity checks to enable, because the sync has finished
    m_checkValidity = CheckValidity::ENABLE;

    return syncResult;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::SetFileSize(uint64_t size) noexcept
{
    CHRONO_MEASUREMENT;

    (void)size;
    ARA_PER_LOG_ERROR() << "not yet implemented";
    return ara::core::Result<void>::FromError(PerErrc::kExtNotImplemented);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<char>
CBlk2Io::PeekChar() const noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return Result<char>::FromError(PerErrc::kExtInternal);
    }

    auto peekResult { ara::core::Result<char>::FromError(PerErrc::kIsEof) };
    auto peek { myStream->peek() };
    if (!m_nextPipeError)
    {
        ARA_PER_LOG_ERROR() << "m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return ara::core::Result<char>::FromError(m_nextPipeError.Error());
    }
    if ((peek >= 0) && (peek <= 0xFF))
    {
        uint8_t tempPeek { static_cast<uint8_t>(peek) };
        peekResult.EmplaceValue(static_cast<char>(tempPeek));
    }
    return peekResult;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<ara::core::Byte>
CBlk2Io::PeekByte() const noexcept
{
    CHRONO_MEASUREMENT;

    auto peekResult { ara::core::Result<ara::core::Byte>::FromError(PerErrc::kIsEof) };
    auto peekCharResult { PeekChar() };
    if (peekCharResult)
    {
        peekResult.EmplaceValue(ara::core::Byte(peekCharResult.Value()));
    }
    else
    {
        peekResult.EmplaceError(peekCharResult.Error());
    }

    return peekResult;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<char>
CBlk2Io::GetChar() noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return Result<char>::FromError(PerErrc::kExtInternal);
    }

    return GetCharImpl();
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<char>
CBlk2Io::GetCharImpl()
{
    CHRONO_MEASUREMENT;

    if (myStream->eof())
    {
        ARA_PER_LOG_ERROR() << "eof reached";
        return Result<char>::FromError(PerErrc::kIsEof);
    }

    char readChar {};
    myStream->get(readChar);

    // Check for failures after reading
    if (!m_nextPipeError)
    {
        ARA_PER_LOG_ERROR() << "m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<char>::FromError(m_nextPipeError.Error());
    }
    else if (myStream->bad())
    {
        ARA_PER_LOG_ERROR() << "read failed stream set to bad";
        return Result<char>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    else if (myStream->eof())  // no need to check failbit as it's always set together with eofbit
    {
        ARA_PER_LOG_ERROR() << "file is empty";
        return Result<char>::FromError(PerErrc::kIsEof);
    }

    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        ARA_PER_LOG_ERROR() << "AlignPutGetPos failed";
        return Result<char>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    return Result<char>::FromValue(readChar);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<ara::core::Byte>
CBlk2Io::GetByte() noexcept
{
    CHRONO_MEASUREMENT;

    auto getResult { ara::core::Result<ara::core::Byte>::FromError(PerErrc::kIsEof) };
    auto getCharResult { this->GetChar() };
    if (getCharResult)
    {
        getResult.EmplaceValue(ara::core::Byte(getCharResult.Value()));
    }
    else
    {
        getResult.EmplaceError(getCharResult.Error());
    }

    return getResult;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: String for reading from file
Result<ara::core::String>
CBlk2Io::ReadText() noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "myStream is nullptr";
        return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    }

    if (myStream->eof())
    {
        ARA_PER_LOG_ERROR() << "File Eof reached";
        return Result<ara::core::String>::FromError(PerErrc::kIsEof);
    }

    ara::core::String result {};
    constexpr const int count { 128 };

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49664: This value is not used on several paths, but used on a specific path
    std::streamsize startPosition { myStream->tellg() };
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49664: This value is not used on several paths, but used on a specific path
    std::streamsize readLength { 0 };

    while (*myStream.get())
    {
        char buf[count];
        myStream->read(buf, count);
        readLength = myStream->gcount();
        try
        {
            result.append(buf, static_cast<uint64_t>(readLength));
        }
        catch (std::bad_alloc&)
        {
            return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
        }
    }

    // stream fail check after read
    if (!m_nextPipeError)
    {
        ARA_PER_LOG_ERROR() << "m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<ara::core::String>::FromError(m_nextPipeError.Error());
    }
    if (myStream->bad())
    {
        ARA_PER_LOG_ERROR() << "read failed stream set to bad";
        return ara::core::Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    // set the pos to eof after read
    if (myStream->eof())
    {
        // clear the stream status when EOF/Fail/Bad bit is set, otherwise seekg is not possible
        myStream->clear();

        // iostream::read sets the position to an invalid value, so set it to the correct position
        myStream->seekg(startPosition + readLength);

        // set the pos to eof after read
        if (result.empty())  // it seems file is empty or the file position is already at EOF,hence nothing is
                             // read into string
        {
            ARA_PER_LOG_ERROR() << "kIsEof ,file is empty";
            return ara::core::Result<ara::core::String>::FromError(PerErrc::kIsEof);
        }
        return Result<ara::core::String>::FromValue(std::move(result));
    }
    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        ARA_PER_LOG_ERROR() << "AlignPutGetPos failed";  // log the error
        return ara::core::Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    return Result<ara::core::String>::FromValue(std::move(result));
}

/// @detail Dynamic Allocations mem_pool[pipeline]: non-pmr string of n chars
Result<ara::core::String>
CBlk2Io::ReadText(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "myStream is nullptr";
        return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    }

    if (myStream->eof())
    {
        ARA_PER_LOG_ERROR() << "File Eof reached";
        return Result<ara::core::String>::FromError(PerErrc::kIsEof);
    }
    ara::core::String result {};
    constexpr const int count { 128 };
    uint64_t loopnum { n / static_cast<uint64_t>(count) };
    uint64_t lastnum { n % static_cast<uint64_t>(count) };
    uint64_t i { 0U };

    while ((*myStream.get()) && (i <= loopnum))
    {
        char buf[count];
        if (i != loopnum)
        {
            myStream->read(buf, count);
            try
            {
                result.append(buf, static_cast<uint64_t>(myStream->gcount()));
            }
            catch (std::bad_alloc&)
            {
                ARA_PER_LOG_ALLOC_FAILED(myStream->gcount(),
                                         "appending file content to ara::core::String");
                return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            if (lastnum == 0U)
            {
                break;
            }
            myStream->read(buf, static_cast<std::streamsize>(lastnum));
            try
            {
                result.append(buf, static_cast<uint64_t>(myStream->gcount()));
            }
            catch (std::bad_alloc&)
            {
                ARA_PER_LOG_ALLOC_FAILED(myStream->gcount(),
                                         "appending file content to ara::core::String");
                return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
            }
        }
        i++;
    }

    // stream fail check after read
    if (!m_nextPipeError)
    {
        ARA_PER_LOG_ERROR() << "m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<ara::core::String>::FromError(m_nextPipeError.Error());
    }
    if (myStream->bad())
    {
        ARA_PER_LOG_ERROR() << "read failed stream set to bad";
        return Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    if (myStream->eof())
    {
        // set the pos to eof after read
        if (result.empty())  // it seems file is empty or the file position is already at EOF,hence nothing is read
                             // into string
        {
            ARA_PER_LOG_ERROR() << "kIsEof ,file is empty";
            return Result<ara::core::String>::FromError(PerErrc::kIsEof);
        }
        return Result<ara::core::String>::FromValue(std::move(result));
    }

    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        ARA_PER_LOG_ERROR() << "AlignPutGetPos failed";  // log the error
        return Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    return Result<ara::core::String>::FromValue(std::move(result));
}

/// @detail Dynamic Allocations mem_pool[pipeline]: GlobalConstants::DRIVER_BLOCK_SIZE many chars
ara::core::Result<ara::core::String>
CBlk2Io::RecoverData() noexcept
{
    m_recovery = true;

    auto res { ReadText(GlobalConstants::DRIVER_BLOCK_SIZE) };

    m_recovery = false;

    return res;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: non-pmr Vector of the contents of the file
ara::core::Result<ara::core::Vector<ara::core::Byte>>
CBlk2Io::ReadBinary() noexcept
{
    CHRONO_MEASUREMENT;

    // read the text from file
    auto readText { ReadText() };
    if (!readText)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(readText.Error());
    }

    // convert text to binary and return the value
    try
    {
        Vector<Byte> byteVector { readText->begin(), readText->end() };
        return Result<Vector<Byte>>::FromValue(std::move(byteVector));
    }
    catch (std::bad_alloc&)
    {
        return Result<Vector<Byte>>::FromError(PerErrc::kExtInternal);
    }
}

/// @detail Dynamic Allocations mem_pool[pipeline]: non-pmr Vector of the contents of the file, until n
ara::core::Result<ara::core::Vector<ara::core::Byte>>
CBlk2Io::ReadBinary(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    // read the text from file
    auto readText { ReadText(n) };
    if (!readText)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(readText.Error());
    }

    // convert text to binary and return the value
    Vector<Byte> byteVector { readText->begin(), readText->end() };
    return Result<Vector<Byte>>::FromValue(std::move(byteVector));
}

/// @detail Dynamic Allocations mem_pool[pipeline]: non-pmr string of file contents
ara::core::Result<ara::core::String>
CBlk2Io::ReadLine(char delim) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    }

    // Get the file start position, and set the read length counter to 0
    std::streamsize startPosition { myStream->tellg() };
    std::streamsize readLength { 0 };
    ara::core::String stringToConstruct {};

    // Use CBlk2Io::GetCharImpl() to read the char one by one from stream buffer
    // Break the loop if
    // 1. It returns an ara::core error object or stream error(s) if there is a problem in reading (or)
    // 2. Delimiter is reached
    while (1)
    {
        auto getCharResult { GetCharImpl() };   // Read a char from stream
        if (getCharResult && myStream->good())  // Process the read data only if result is valid and no stream error
        {
            char readCharFromStream;
            readCharFromStream = getCharResult.Value();
            readLength++;  // adjust the read count
            if (readCharFromStream == delim)
            {
                // Delimiter reached, return the built string
                return Result<ara::core::String>::FromValue(std::move(stringToConstruct));
            }
            try
            {
                stringToConstruct += readCharFromStream;  // Build the string by adding char by char
            }
            catch (std::bad_alloc&)
            {
                ARA_PER_LOG_ALLOC_FAILED("1 chars", "Appending char to ara::core::String");
                return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "GetCharImpl() returned error";

            // Propagate errors returned from GetCharImpl()
            if (getCharResult.Error() == PerErrc::kIsEof)
            {
                if (stringToConstruct.empty())
                {
                    ARA_PER_LOG_ERROR() << "kIsEof";
                    // File is empty, or the position is already at EOF - nothing is read into string
                    return Result<ara::core::String>::FromError(PerErrc::kIsEof);
                }

                // Delimiter was not found, return the remaining data present until EOF
                if (myStream->eof())
                {
                    // clear eof bad bit as it is expected in this case
                    myStream->clear();
                    // set cursor position to the final character rather than EOF
                    myStream->seekg(startPosition + readLength);
                }
                return Result<ara::core::String>::FromValue(std::move(stringToConstruct));
            }
            else if (!getCharResult)
            {
                // Return any other errors returned from GetCharImpl()
                return Result<ara::core::String>::FromError(getCharResult.Error());
            }
            else
            {
                ARA_PER_LOG_ERROR() << "PerErrc::kExtInternal";
                return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
            }
        }
    }
}

/// @brief Get the position in byte in the file from start
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
uint64_t
CBlk2Io::GetPosition() const noexcept
{
    CHRONO_MEASUREMENT;

    uint64_t position { 0U };

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream not initialised";
        return std::numeric_limits<uint64_t>::max();
    }

    // Clear the stream status when EOF/Fail/Bad bit is set, otherwise tellg is not possible
    if (!myStream->good())
    {
        myStream->clear();
    }

    auto streamPosition { myStream->tellg() };
    if (streamPosition != -1)
    {
        position = static_cast<uint64_t>(streamPosition);
    }
    else
    {
        // tellg() returned -1, returns 0 in this case
        ARA_PER_LOG_ERROR() << "tellg() internally obtained -1";
    }

    return position;
}

/// @brief Set the position in byte in the file from start
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream not initialised";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Clear the stream status when EOF bit is set, otherwise seeking is not possible
    if (myStream->eof())
    {
        myStream->clear();
    }

    auto setPositionResult { ara::core::Result<void>::FromError(PerErrc::kInvalidPosition) };
    myStream->seekg(position);

    // check for the status of stream to find if seek operation was successful
    if (myStream->good())
    {
        setPositionResult.EmplaceValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "seekg() operation was not successful";
    }

    myStream->clear();
    return setPositionResult;
}

/// @brief Set the position in byte in the file in relation to the current position
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint64_t>
CBlk2Io::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream not initialised";
        return Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }

    // Clear the stream status when EOF bit is set, otherwise seeking is not possible
    if (myStream->eof())
    {
        myStream->clear();
    }

    auto movePositionResult { ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition) };

    std::ios_base::seekdir seekDir;
    switch (origin)
    {
        case ara::per::Origin::kBeginning:
            seekDir = std::ios_base::beg;
            break;
        case ara::per::Origin::kEnd:
            seekDir = std::ios_base::end;
            break;
        case ara::per::Origin::kCurrent:
            seekDir = std::ios_base::cur;
            break;
        default:
            ARA_PER_LOG_ERROR() << "Seek_dir not handled in switch statement";
            return Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }

    myStream->seekg(offset, seekDir);

    // check for the status of stream to find if seek operation was successful
    if (myStream->good())
    {
        movePositionResult.EmplaceValue(GetPosition());

        if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
        {
            ARA_PER_LOG_ERROR() << "AlignPutGetPos failed";  // log the error
            return Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "seekg() operation was not successful";
    }

    myStream->clear();
    return movePositionResult;
}

/// @brief end of file reached
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
bool
CBlk2Io::IsEof() const noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return false;
    }

    // Clear the stream status when EOF/Fail/Bad bit is set, otherwise peek is not possible
    if (!myStream->good())
    {
        myStream->clear();
    }

    myStream->peek();

    return myStream->eof();
}

/// @brief Aligns the position of get and put area
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
std::iostream::pos_type
CBlk2Io::AlignPutGetPos(AlignPos alignPos)
{
    CHRONO_MEASUREMENT;

    std::iostream::pos_type position { -1 };

    // it is an internal fn, it is always called after checking stream is not null
    // redundant and no value addition checking here again
    if (myStream->good())
    {
        if (alignPos == AlignPos::eGetToPut)
        {
            position = myStream->tellg();
        }
        else
        {
            position = myStream->tellp();
        }

        if (position != -1)
        {
            if (alignPos == AlignPos::eGetToPut)
            {
                myStream->seekp(position);
            }
            else
            {
                myStream->seekg(position);
            }
        }
    }

    return position;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::Write(const char* s, std::streamsize n, ara::core::String str)
{
    CHRONO_MEASUREMENT;
    if (!myStream.get())
    {
        ARA_PER_LOG_ERROR() << "stream is nullptr";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    if (n == 0)
    {
        // no data to write
        // NOTE: even if the pointer is nullptr success shall be returned
        return ara::core::Result<void>::FromValue();
    }
    else if (s != nullptr)
    {
        // When using OpenMode::kAppend, we must always seek to the end before writing
        if ((m_openMode & utils::ExtnOpenMode::kAppend) == utils::ExtnOpenMode::kAppend)
        {
            auto moveRes { MovePosition(ara::per::Origin::kEnd, 0) };
            if (!moveRes)
            {
                ARA_PER_LOG_ERROR() << "failed to move position to end of file to append";
                return ara::core::Result<void>::FromError(moveRes.Error());
            }
        }

        myStream->write(s, n);

        if (AlignPutGetPos(AlignPos::ePutToGet) == -1)
        {
            ARA_PER_LOG_ERROR() << str << "kPhysicalStorageFailure";
            return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        }

        return ara::core::Result<void>::FromValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "s is nullptr";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
}

/// @brief IPipeMediator interface for read, read from next pipe
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint32_t>
CBlk2Io::PipeReadFwd(uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;

    if (m_next)
    {
        if (m_recovery)
        {
            m_nextPipeError = m_next->recover(block, blockId);
        }
        else
        {
            m_nextPipeError = m_next->read(block, blockId, CheckValidity::ENABLE);
        }
    }
    else
    {
        m_nextPipeError.EmplaceError(PerErrc::kExtInternal);
    }
    return m_nextPipeError;
}

/// @brief IPipeMediator interface for write, write to next pipe
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<uint32_t>
CBlk2Io::PipeWriteFwd(uint8_t* block, const uint32_t blockId, uint32_t datasize)
{
    CHRONO_MEASUREMENT;

    if (m_next)
    {
        // Because we can't pass a CheckValidity variable to cstreambuffer, use an internally held value
        // to determine what state to pass it in to redundancy.
        m_nextPipeError = m_next->write(block, blockId, datasize, m_checkValidity);
    }
    else
    {
        m_nextPipeError.EmplaceError(PerErrc::kExtInternal);
    }

    return m_nextPipeError;
}

/// @brief IPipeMediator interface for ioctl, pass cmd to next pipe
/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::PipeIoctlFwd(PipeIoctl cmd)
{
    return ioctl(cmd);
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
uint64_t
CBlk2Io::GetFileContentSize() const noexcept
{
    CHRONO_MEASUREMENT;
    return GetSize();
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
uint64_t
CBlk2Io::GetSize() const noexcept
{
    CHRONO_MEASUREMENT;

    uint64_t totalFileSize { 0U };

    // Get the size of the file on the filesystem and add to the total file size
    auto sizeRes { utils::FileSystemHelper::getOccupiedSizeSingleObject(m_masterFilePath.c_str()) };
    uint64_t fileContentSize { sizeRes.HasValue() ? sizeRes.Value() : 0U };
    totalFileSize += fileContentSize;

    // If there's any data in the buffer that has not yet been persisted, we need to check if that would increase the
    // size of the file if persisted. We can't just use the size of the buffer, because it may contain data that would
    // be persisted over the top of existing data in the file, and therefore not increase the file size.
    if (myStreambuffer->hasWriteDataInBuffer())
    {
        // Calculate the ID of the last block in the file (first block is 0)
        uint64_t lastBlockIdInFile { fileContentSize / GlobalConstants::DRIVER_BLOCK_SIZE };

        // If the current block ID in the buffer is greater than or equal to the last block ID in the file, it may
        // contain data that may make the file size grow if it is persisted to the file
        if (myStreambuffer->getCurrentBlockId() >= lastBlockIdInFile)
        {
            // Calculate how many bytes are occupied in the last block of the file on the filesystem
            uint64_t occupiedBytesInLastBlock { fileContentSize % GlobalConstants::DRIVER_BLOCK_SIZE };

            // Calculate the number of excess bytes in buffer that haven't been persisted to the file yet and add to the
            // total file size
            // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            totalFileSize += static_cast<uint64_t>(myStreambuffer->getBufferLength()) - occupiedBytesInLastBlock;
        }
    }

    return totalFileSize;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<bool>
CBlk2Io::getRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<bool> result { 0 };
    if (m_next)
    {
        result = m_next->getRecoveredFlag();
    }
    else
    {
        result = Result<bool>::FromError(PerErrc::kExtInternal);
    }
    return result;
}

/// @detail Dynamic Allocations mem_pool[pipeline]: 0
ara::core::Result<void>
CBlk2Io::clearRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<void> result {};
    if (m_next)
    {
        result = m_next->clearRecoveredFlag();
    }
    else
    {
        result = Result<void>::FromError(PerErrc::kExtInternal);
    }
    return result;
}

}  // namespace pipeline
