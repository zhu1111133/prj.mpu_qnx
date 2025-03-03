/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "pipeline/blk2io.h"

#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"

#include "ara/per/per_error_domain.h"

#include <cstdio>
#include <cstring>

using ara::core::Byte;
using ara::core::Result;
using ara::core::String;
using ara::core::Vector;

using ara::per::PerErrc;
using utils::GlobalConstants;

namespace pipeline
{

using utils::Log;

CBlk2Io::CBlk2Io()
    : myStream(nullptr)
    , myStreambuffer(nullptr)
    , m_nextPipeError(PerErrc::kExtInternal)
    , m_recovery(false)
{
    CHRONO_MEASUREMENT;

    myStreambuffer = new cstreambuffer(dynamic_cast<IPipeMediator*>(this));
    myStream = new std::iostream(myStreambuffer);
}

CBlk2Io::~CBlk2Io()
{
    CHRONO_MEASUREMENT;

    delete myStream;
    delete myStreambuffer;
}

ara::core::Result<void>
CBlk2Io::connectDriver(std::shared_ptr<CIDriver> driver)
{
    (void)driver;
    CHRONO_MEASUREMENT;

    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<uint32_t>
CBlk2Io::read(uint8_t* block, uint32_t blockId, bool appInitiatedRecoveryInProgress)
{
    (void)block;
    (void)blockId;
    (void)appInitiatedRecoveryInProgress;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<uint32_t>
CBlk2Io::recover(uint8_t* block, uint32_t blockId, bool appInitiatedRecoveryInProgress)
{
    (void)block;
    (void)blockId;
    (void)appInitiatedRecoveryInProgress;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<uint32_t>
CBlk2Io::write(uint8_t* block, uint32_t blockId, uint32_t datasize, bool appInitiatedRecoveryInProgress)
{
    (void)block;
    (void)blockId;
    (void)datasize;
    (void)appInitiatedRecoveryInProgress;
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<void>
CBlk2Io::seek_p(const uint32_t blockId)
{
    (void)blockId;
    CHRONO_MEASUREMENT;

    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<uint32_t>
CBlk2Io::tell_p()
{
    CHRONO_MEASUREMENT;

    return ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal);
}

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

ara::core::Result<void>
CBlk2Io::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    CHRONO_MEASUREMENT;

    m_next = std::move(pipe);
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void>
CBlk2Io::WriteText(ara::core::StringView s) noexcept
{
    CHRONO_MEASUREMENT;

    return Write(s.data(), s.size(), "CBlk2Io::WriteText-");
}

ara::core::Result<void>
CBlk2Io::WriteBinary(ara::core::Span<const ara::core::Byte> b) noexcept
{
    CHRONO_MEASUREMENT;

    return Write(reinterpret_cast<const char*>(b.data()), b.size(), "CBlk2Io::WriteBinary-");
}

ara::per::ReadWriteAccessor&
CBlk2Io::operator<<(ara::core::StringView string) noexcept
{
    CHRONO_MEASUREMENT;
    Write(string.data(), string.size(), "CBlk2Io::operator<<-");
    return *this;
}

ara::core::Result<void>
CBlk2Io::SyncToFile() noexcept
{
    CHRONO_MEASUREMENT;
    return SyncToFileImpl(false);
}

ara::core::Result<void>
CBlk2Io::SyncToFileImpl(bool appInitiatedRecoveryInProgress) noexcept
{
    CHRONO_MEASUREMENT;

    m_appInitiatedRecoveryInProgress = appInitiatedRecoveryInProgress;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::SyncToFile : stream is nullptr";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto syncResult = ara::core::Result<void>::FromValue();
    auto syncRet = myStream->sync();
    if (syncRet == -1)
    {
        Log.LogError() << "CBlk2Io::SyncToFile : sync failed";
        syncResult.EmplaceError(PerErrc::kPhysicalStorageFailure);
    }

    if (m_appInitiatedRecoveryInProgress)
    {
        m_appInitiatedRecoveryInProgress = false;
    }

    return syncResult;
}

ara::core::Result<void>
CBlk2Io::SetFileSize(uint64_t size) noexcept
{
    CHRONO_MEASUREMENT;

    (void)size;
    Log.LogError() << "CBlk2Io::SetFileSize() not yet implemented";
    return ara::core::Result<void>::FromError(PerErrc::kExtNotImplemented);
}

ara::core::Result<char>
CBlk2Io::PeekChar() const noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::PeekChar : stream is nullptr";
        return Result<char>::FromError(PerErrc::kExtInternal);
    }

    auto peekResult = ara::core::Result<char>::FromError(PerErrc::kIsEof);
    auto peek = myStream->peek();
    if (!m_nextPipeError)
    {
        Log.LogError() << "CBlk2Io::PeekChar : m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return ara::core::Result<char>::FromError(m_nextPipeError.Error());
    }
    if ((peek >= 0) && (peek <= 0xFF))
    {
        peekResult.EmplaceValue(static_cast<char>(peek));
    }
    return peekResult;
}

ara::core::Result<ara::core::Byte>
CBlk2Io::PeekByte() const noexcept
{
    CHRONO_MEASUREMENT;

    auto peekResult = ara::core::Result<ara::core::Byte>::FromError(PerErrc::kIsEof);
    auto peekCharResult = PeekChar();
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

ara::core::Result<char>
CBlk2Io::GetChar() noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": stream is nullptr";
        return Result<char>::FromError(PerErrc::kExtInternal);
    }

    return GetCharImpl();
}

ara::core::Result<char>
CBlk2Io::GetCharImpl()
{
    CHRONO_MEASUREMENT;

    if (myStream->eof())
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": eof reached";
        return Result<char>::FromError(PerErrc::kIsEof);
    }

    auto getResult = Result<char>::FromError(PerErrc::kIsEof);

    char readChar {};
    myStream->get(readChar);

    // Check for failures after reading
    if (!m_nextPipeError)
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<char>::FromError(m_nextPipeError.Error());
    }
    else if (myStream->bad())
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": read failed stream set to bad";
        return Result<char>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    else if (myStream->eof())  // no need to check failbit as it's always set together with eofbit
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": file is empty";
        return Result<char>::FromError(PerErrc::kIsEof);
    }

    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": AlignPutGetPos failed";
        return Result<char>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    return Result<char>::FromValue(readChar);
}

ara::core::Result<ara::core::Byte>
CBlk2Io::GetByte() noexcept
{
    CHRONO_MEASUREMENT;

    auto getResult = ara::core::Result<ara::core::Byte>::FromError(PerErrc::kIsEof);
    auto getCharResult = this->GetChar();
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

Result<String>
CBlk2Io::ReadText() noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::ReadText : myStream is nullptr";
        return Result<String>::FromError(PerErrc::kExtInternal);
    }

    if (myStream->eof())
    {
        Log.LogError() << "CBlk2Io::ReadText : File Eof reached";
        return Result<String>::FromError(PerErrc::kIsEof);
    }

    String result;
    constexpr const int count = 128;
    char buf[count];

    while (*myStream)
    {
        myStream->read(buf, count);
        result.append(buf, myStream->gcount());
    }

    // stream fail check after read
    if (!m_nextPipeError)
    {
        Log.LogError() << "CBlk2Io::ReadText : m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<ara::core::String>::FromError(m_nextPipeError.Error());
    }
    if (myStream->bad())
    {
        Log.LogError() << "CBlk2Io::ReadText : read failed stream set to bad";
        return ara::core::Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    // set the pos to eof after read
    if (myStream->eof())
    {
        // set the pos to eof after read
        if (result.empty())  // it seems file is empty or the file postion is already at EOF,hence nothing is
                             // read into string
        {
            Log.LogError() << "ReadText() : kIsEof ,file is empty";
            return ara::core::Result<ara::core::String>::FromError(PerErrc::kIsEof);
        }
        return Result<String>::FromValue(std::move(result));
    }
    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        Log.LogError() << "CBlk2Io::ReadText() : AlignPutGetPos failed";  // log the error
        return ara::core::Result<ara::core::String>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    return Result<String>::FromValue(std::move(result));
}

Result<String>
CBlk2Io::ReadText(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::ReadText(n) : myStream is nullptr";
        return Result<String>::FromError(PerErrc::kExtInternal);
    }

    if (myStream->eof())
    {
        Log.LogError() << "CBlk2Io::ReadText(n) : File Eof reached";
        return Result<String>::FromError(PerErrc::kIsEof);
    }

    String result;
    constexpr const int count = 128;
    char buf[count];
    uint64_t loopnum = n / count;
    uint64_t lastnum = n % count;
    uint64_t i = 0;

    while ((*myStream) && (i <= loopnum))
    {
        if (i != loopnum)
        {
            myStream->read(buf, count);
            result.append(buf, myStream->gcount());
        }
        else
        {
            if (lastnum == 0)
            {
                break;
            }
            myStream->read(buf, lastnum);
            result.append(buf, myStream->gcount());
        }
        i++;
    }

    // stream fail check after read
    if (!m_nextPipeError)
    {
        Log.LogError() << "CBlk2Io::ReadText(n) : m_nextPipeError returned error " << m_nextPipeError.Error().Message();
        return Result<String>::FromError(m_nextPipeError.Error());
    }
    if (myStream->bad())
    {
        Log.LogError() << "CBlk2Io::ReadText(n) : read failed stream set to bad";
        return Result<String>::FromError(PerErrc::kPhysicalStorageFailure);
    }

    if (myStream->eof())
    {
        // set the pos to eof after read
        if (result.empty())  // it seems file is empty or the file postion is already at EOF,hence nothing is read
                             // into string
        {
            Log.LogError() << "ReadText(n): kIsEof ,file is empty";
            return Result<String>::FromError(PerErrc::kIsEof);
        }
        return Result<String>::FromValue(std::move(result));
    }

    if (AlignPutGetPos(AlignPos::eGetToPut) == -1)
    {
        Log.LogError() << "CBlk2Io::ReadText(n) : AlignPutGetPos failed";  // log the error
        return Result<String>::FromError(PerErrc::kPhysicalStorageFailure);
    }
    return Result<String>::FromValue(std::move(result));
}

ara::core::Result<ara::core::String>
CBlk2Io::RecoverData() noexcept
{
    m_recovery = true;

    auto res = ReadText(GlobalConstants::driverBlockSize);

    m_recovery = false;

    return res;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
CBlk2Io::ReadBinary() noexcept
{
    CHRONO_MEASUREMENT;

    // read the text from file
    auto readText = ReadText();
    if (!readText)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(readText.Error());
    }

    // convert text to binary and return the value
    Vector<Byte> byteVector(readText->begin(), readText->end());
    return Result<Vector<Byte>>::FromValue(std::move(byteVector));
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
CBlk2Io::ReadBinary(uint64_t n) noexcept
{
    CHRONO_MEASUREMENT;

    // read the text from file
    auto readText = ReadText(n);
    if (!readText)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(readText.Error());
    }

    // convert text to binary and return the value
    Vector<Byte> byteVector(readText->begin(), readText->end());
    return Result<Vector<Byte>>::FromValue(std::move(byteVector));
}

ara::core::Result<ara::core::String>
CBlk2Io::ReadLine(char delim) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << __PRETTY_FUNCTION__ << ": stream is nullptr";
        return Result<String>::FromError(PerErrc::kExtInternal);
    }

    String stringToConstruct;
    char readCharFromStream;

    // Use CBlk2Io::GetCharImpl() to read the char one by one from stream buffer
    // Break the loop if
    // 1. It returns an ara::core error object or stream error(s) if there is a problem in reading (or)
    // 2. Delimiter is reached
    while (1)
    {
        auto getCharResult = GetCharImpl();     // Read a char from stream
        if (getCharResult && myStream->good())  // Process the read data only if result is valid and no stream error
        {
            readCharFromStream = getCharResult.Value();
            if (readCharFromStream == delim)
            {
                // Delimiter reached, return the built string
                return Result<String>::FromValue(std::move(stringToConstruct));
            }
            stringToConstruct += readCharFromStream;  // Build the string by adding char by char
        }
        else
        {
            Log.LogError() << __PRETTY_FUNCTION__ << ": GetCharImpl() returned error";

            // Propagate errors returned from GetCharImpl()
            if (getCharResult.Error() == PerErrc::kIsEof)
            {
                if (stringToConstruct.empty())
                {
                    Log.LogError() << __PRETTY_FUNCTION__ << ": kIsEof";
                    // File is empty, or the position is already at EOF - nothing is read into string
                    return Result<String>::FromError(PerErrc::kIsEof);
                }

                // Delimiter was not found, return the remaining data present until EOF
                return Result<String>::FromValue(std::move(stringToConstruct));
            }
            else if (!getCharResult)
            {
                // Return any other errors returned from GetCharImpl()
                return Result<String>::FromError(getCharResult.Error());
            }
            else
            {
                Log.LogError() << __PRETTY_FUNCTION__ << ": PerErrc::kExtInternal";
                return Result<String>::FromError(PerErrc::kExtInternal);
            }
        }
    }
}

/// Get the position in byte in the file from start
uint64_t
CBlk2Io::GetPosition() const noexcept
{
    CHRONO_MEASUREMENT;

    uint64_t position(0);

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::GetPosition : stream not initialised";
        return std::numeric_limits<uint64_t>::max();
    }

    // Clear the stream status when EOF/Fail/Bad bit is set, otherwise tellg is not possible
    if (!myStream->good())
    {
        myStream->clear();
    }

    auto streamPosition = myStream->tellg();
    if (streamPosition != -1)
    {
        position = streamPosition;
    }
    else
    {
        // tellg() returned -1, returns 0 in this case
        Log.LogError() << "CBlk2Io::GetPosition() : tellg() internally obtained -1";
    }

    return position;
}

/// Set the position in byte in the file from start
ara::core::Result<void>
CBlk2Io::SetPosition(uint64_t position) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::SetPosition : stream not initialised";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Clear the stream status when EOF bit is set, otherwise seeking is not possible
    if (myStream->eof())
    {
        myStream->clear();
    }

    auto setPositionResult = ara::core::Result<void>::FromError(PerErrc::kInvalidPosition);
    myStream->seekg(position);
    // NOTE: to have a consistent seek impl, seek with absolute position is made similar as seek
    // with relative position. Check there for more information

    // myStream->seekp(pos);

    // check for the status of stream to find if seek operation was successful
    if (myStream->good())
    {
        setPositionResult.EmplaceValue();
    }

    return setPositionResult;
}

/// Set the position in byte in the file in relation to the current position
ara::core::Result<uint64_t>
CBlk2Io::MovePosition(ara::per::Origin origin, int64_t offset) noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::MovePosition : stream not initialised";
        return Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }

    // Until seek from end (Feature #17535) is implemented, we should not allow calling the API with Origin::kEnd
    // Doing so causes issues further down when trying to call ReadText() or ReadBinary() on the file, because the
    // end position is not recognised and the file ends up being read in a loop ad infinitum.
    if (origin == ara::per::Origin::kEnd)
    {
        Log.LogError() << "CBlk2Io::MovePosition : seek from end not implemented";
        return Result<uint64_t>::FromError(PerErrc::kExtNotImplemented);
    }

    // Clear the stream status when EOF bit is set, otherwise seeking is not possible
    if (myStream->eof())
    {
        myStream->clear();
    }

    auto movePositionResult = ara::core::Result<uint64_t>::FromError(PerErrc::kInvalidPosition);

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
            Log.LogError() << "Seek_dir not handled in switch statement";
            seekDir = std::ios_base::beg;  // never comes here
    }

    myStream->seekg(offset, seekDir);
    // NOTE: seeking by relationally can make unexpected behaviour with kCurrent if both seekg() and seekp()
    // are called because we always sync up the pointer in cstreambuffer for any operation
    // (for eg, seeking -10 with kCurrent will result efficiently in -20 from current position)
    // Since the cstreambuffer handles the read write operations with single buffer to reduce memory access but the
    // downside the double seek can be avoided by seeking only once thus the well defined abstraction between
    // blk2io and cstreambuffer is affected

    // myStream->seekp(offset, seekDir);

    // check for the status of stream to find if seek operation was successful
    if (myStream->good())
    {
        movePositionResult.EmplaceValue(GetPosition());
    }

    return movePositionResult;
}

/// end of file reached
bool
CBlk2Io::IsEof() const noexcept
{
    CHRONO_MEASUREMENT;

    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::IsEof : stream is nullptr";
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

/// Aligns the position of get and put area
std::iostream::pos_type
CBlk2Io::AlignPutGetPos(AlignPos alignPos)
{
    CHRONO_MEASUREMENT;

    std::iostream::pos_type position(-1);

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

ara::core::Result<void>
CBlk2Io::Write(const char* s, std::streamsize n, ara::core::String str)
{
    CHRONO_MEASUREMENT;
    if (!myStream)
    {
        Log.LogError() << "CBlk2Io::Write : stream is nullptr";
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
        myStream->write(s, n);
        auto retVal = AlignPutGetPos(AlignPos::ePutToGet);
        if (retVal != -1)
        {
            return ara::core::Result<void>::FromValue();
        }
        else
        {
            Log.LogError() << str << "CBlk2Io::Write : kPhysicalStorageFailure";
            return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        }
    }
    else
    {
        Log.LogError() << "CBlk2Io::Write : s is nullptr";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
}

/// IPipeMediator interface for read, read from next pipe
ara::core::Result<uint32_t>
CBlk2Io::PipeReadFwd(uint8_t* block, const uint32_t blockId)
{
    CHRONO_MEASUREMENT;

    if (m_next)
    {
        if (m_recovery)
        {
            m_nextPipeError = m_next->recover(block, blockId, true);
        }
        else
        {
            m_nextPipeError = m_next->read(block, blockId, false);
        }
    }
    else
    {
        m_nextPipeError.EmplaceError(PerErrc::kExtInternal);
    }
    return m_nextPipeError;
}

/// IPipeMediator interface for write, write to next pipe
ara::core::Result<uint32_t>
CBlk2Io::PipeWriteFwd(uint8_t* block, const uint32_t blockId, uint32_t datasize)
{
    CHRONO_MEASUREMENT;

    if (m_next)
    {
        m_nextPipeError = m_next->write(block, blockId, datasize, m_appInitiatedRecoveryInProgress);
    }
    else
    {
        m_nextPipeError.EmplaceError(PerErrc::kExtInternal);
    }

    return m_nextPipeError;
}

/// IPipeMediator interface for ioctl, pass cmd to next pipe
ara::core::Result<void>
CBlk2Io::PipeIoctlFwd(PipeIoctl cmd)
{
    return ioctl(cmd);
}

uint64_t
CBlk2Io::GetSize() const noexcept
{
    CHRONO_MEASUREMENT;

    Log.LogError() << "CBlk2Io::GetSize() not implemented";
    return 0;
}

ara::core::Result<bool>
CBlk2Io::getRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<bool> result = 0;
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

ara::core::Result<void>
CBlk2Io::clearRecoveredFlag()
{
    CHRONO_MEASUREMENT;
    Result<void> result;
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

uint64_t
CBlk2Io::getExtendedSize(const uint64_t masterFileSize) const
{
    CHRONO_MEASUREMENT;
    uint64_t size = 0;
    Log.LogDebug() << "CBlk2Io::getExtendedSize: masterFileSize:" << masterFileSize;
    if (m_next)
    {
        size = m_next->getExtendedSize(masterFileSize);
        Log.LogDebug() << "CBlk2Io::getExtendedSize: fwd to m_next extended size:" << size;
    }
    return size;
}

}  // namespace pipeline
