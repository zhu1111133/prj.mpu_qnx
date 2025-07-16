/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "pipeline/posix_filehandler.h"

#include "pipeline/idriver.h"
#include "utils/chrono_measurement.h"
#include "utils/logging.h"

#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

namespace pipeline
{

using namespace ara::per;

using utils::Log;

constexpr int FD_UNINITIALISED = -1;

PosixFileHandler::PosixFileHandler() : m_fd(FD_UNINITIALISED)
{
    CHRONO_MEASUREMENT;
}

PosixFileHandler::PosixFileHandler(const ara::core::String& path, const ExtnOpenMode openMode) : m_fd(FD_UNINITIALISED)
{
    CHRONO_MEASUREMENT;

    // Open the file descriptor with the passed arguments
    Open(path, openMode);
}

PosixFileHandler::~PosixFileHandler()
{
    CHRONO_MEASUREMENT;

    // Close the file descriptor if it's still open
    if (m_fd != -1)
    {
        static_cast<void>(Close());  // nothing to switch here, depending on what Close() returns
    }
}

ara::core::Result<void>
PosixFileHandler::Open(const ara::core::String& path, const ExtnOpenMode openMode)
{
    CHRONO_MEASUREMENT;

    // Only open a new file descriptor if one isn't already held open in this object
    if (m_fd == FD_UNINITIALISED)
    {
        // Add O_CREAT flag to create the file if it does not exist
        unsigned int bitMaskBuffer = static_cast<unsigned int>(ConvertToPosixOpenFlags(openMode)) |
                                     static_cast<unsigned int>(O_CREAT);
        const int flags = static_cast<int>(bitMaskBuffer);

        // Because O_CREAT is set, we also need to set the mode bits for future access to the file
        const mode_t mode = static_cast<mode_t>(static_cast<uint32_t>(S_IRUSR) | static_cast<uint32_t>(S_IWUSR));

        const int fd = ::open(path.c_str(), flags, mode);
        if (fd == -1)
        {
            Log.LogError() << "PosixFileHandler::" << __func__ << "failed to open file" << path << ErrnoToStr();
            return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
        }

        Log.LogVerbose() << "PosixFileHandler::" << __func__ << "successfully opened file" << path << " with fd" << fd;
        m_fd = fd;
    }
    else
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed - a file is already open";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void>
PosixFileHandler::Close()
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed - no valid file descriptor";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    if (::close(m_fd) == -1)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed to close file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
    }

    Log.LogVerbose() << "PosixFileHandler::" << __func__ << "successfully closed file descriptor" << m_fd;

    // Clear the internally held file descriptor
    m_fd = FD_UNINITIALISED;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Read(ara::core::Span<char> s) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed - no valid file descriptor";
        return ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal);
    }

    const ssize_t bytesRead = ::read(m_fd, s.data(), s.size());
    if (bytesRead == -1)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed to read from file descriptor" << m_fd
                       << ErrnoToStr();
        return ara::core::Result<std::uint32_t>::FromError(ConvertErrnoToAraPerError());
    }

    Log.LogVerbose() << "PosixFileHandler::" << __func__ << "successfully read" << bytesRead
                     << "bytes from file descriptor" << m_fd;

    // Even if ssize_t is a signed 64 type, casting to u32 is fine because we've checked it's non-negative
    return ara::core::Result<std::uint32_t>::FromValue(static_cast<std::uint32_t>(bytesRead));
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Write(ara::core::Span<const char> s) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed - no valid file descriptor";
        return ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal);
    }

    const ssize_t bytesWritten = ::write(m_fd, s.data(), s.size());
    if (bytesWritten == -1)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << "failed to write to file descriptor" << m_fd
                       << ErrnoToStr();
        return ara::core::Result<std::uint32_t>::FromError(ConvertErrnoToAraPerError());
    }
    else if (static_cast<size_t>(bytesWritten) < s.size())
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed to write to file descriptor" << m_fd << ", wrote"
                       << bytesWritten << "bytes out of" << s.size();
        return ara::core::Result<std::uint32_t>::FromError(ara::per::PerErrc::kOutOfStorageSpace);
    }

    Log.LogVerbose() << "PosixFileHandler::" << __func__ << " successfully wrote" << bytesWritten
                     << "bytes to file descriptor" << m_fd;

    return ara::core::Result<std::uint32_t>::FromValue(static_cast<std::uint32_t>(bytesWritten));
}

ara::core::Result<std::uint64_t>
PosixFileHandler::Seek(const pipeline::IFileHandler::Origin origin, std::int64_t offset) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed - no valid file descriptor";
        return ara::core::Result<std::uint64_t>::FromError(PerErrc::kExtInternal);
    }

    // Convert from IFileHandler::Origin to POSIX-style 'whence'
    int whence;
    if (origin == pipeline::IFileHandler::Origin::kBeginning)
    {
        whence = SEEK_SET;
    }
    else if (origin == pipeline::IFileHandler::Origin::kCurrent)
    {
        whence = SEEK_CUR;
    }
    else
    {
        whence = SEEK_END;
    }

    const off64_t newOffset = ::lseek64(m_fd, static_cast<off64_t>(offset), whence);
    if (newOffset == -1)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed to reposition file offset for file descriptor"
                       << m_fd << ErrnoToStr();
        return ara::core::Result<std::uint64_t>::FromError(ConvertErrnoToAraPerError());
    }

    Log.LogVerbose() << "PosixFileHandler::" << __func__
                     << "successfully repositioned the file offset of file descriptor" << m_fd << "to" << newOffset;

    return ara::core::Result<std::uint64_t>::FromValue(static_cast<std::uint64_t>(newOffset));
}

ara::core::Result<void>
PosixFileHandler::Flush() const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed - no valid file descriptor";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Flush all modified data to the disk
    if (::fsync(m_fd) == -1)
    {
        Log.LogError() << "PosixFileHandler::" << __func__ << " failed to flush file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
    }

    Log.LogVerbose() << "PosixFileHandler::" << __func__ << " successfully flushed file descriptor" << m_fd;

    return ara::core::Result<void>::FromValue();
}

ara::core::ErrorCode
PosixFileHandler::ConvertErrnoToAraPerError()
{
    CHRONO_MEASUREMENT;

    ara::core::ErrorCode retVal = PerErrc::kExtInternal;

    switch (errno)
    {
        case EIO:
        case EACCES:
        case EBUSY:
        case EFBIG:
        case EOVERFLOW:
        case ENFILE:
        case ENODEV:
        case ENOTDIR:
        case EROFS:
        case EPERM:
        case ETXTBSY:
        {
            retVal = ara::per::PerErrc::kPhysicalStorageFailure;
            break;
        }

        case ENOSPC:
        case EDQUOT:
        {
            retVal = ara::per::PerErrc::kOutOfStorageSpace;
            break;
        }

        default:
        {
            // retVal is defaulted to kExtInternal
            break;
        }
    }

    return retVal;
}

int
PosixFileHandler::ConvertToPosixOpenFlags(const ExtnOpenMode mode)
{
    CHRONO_MEASUREMENT;

    // Conversion table for read-write permissions on open. Realistically, at least one of kExtnOut or kExtnIn should be
    // provided. In case neither is, default value of read-only is chosen. kBinary is ignored, because in POSIX land,
    // binary access is meaningless (text and binary mode are the same thing).
    // +----------+---------+----------+
    // | kExtnOut | kExtnIn | flag     |
    // +----------+---------+----------+
    // | 0        | 0       | O_RDONLY |
    // | 0        | 1       | O_RDONLY |
    // | 1        | 0       | O_WRONLY |
    // | 1        | 1       | O_RDWR   |
    // +----------+---------+----------+

    int convertedMode = O_RDONLY;

    if (static_cast<bool>(mode & ExtnOpenMode::kExtnOut))
    {
        convertedMode = static_cast<bool>(mode & ExtnOpenMode::kExtnIn) ? O_RDWR : O_WRONLY;
    }

    // In addition to read-write permissions, we have the O_APPEND and O_TRUNC flags

    if (static_cast<bool>(mode & ExtnOpenMode::kAppend))
    {
        unsigned int bitMaskBuffer = static_cast<unsigned int>(convertedMode) | static_cast<unsigned int>(O_APPEND);
        convertedMode = static_cast<int>(bitMaskBuffer);
    }

    if (static_cast<bool>(mode & ExtnOpenMode::kTruncate))
    {
        unsigned int bitMaskBuffer = static_cast<unsigned int>(convertedMode) | static_cast<unsigned int>(O_TRUNC);
        convertedMode = static_cast<int>(bitMaskBuffer);
    }

    // kAtTheBeginning and kAtTheEnd are ignored, because there are no open modes in POSIX for determinining the
    // position. Instead, we defer that functionality to open()

    return convertedMode;
}

ara::core::String
PosixFileHandler::ErrnoToStr()
{
    CHRONO_MEASUREMENT;

    // To get around the issue of different strerror_r implementations in Linux and QNX, use a solution explained in an
    // article at http://www.club.cc.cmu.edu/~cmccabe/blog_strerror.html

    ara::core::Array<char, 256> buf;
    ara::core::String retVal {};

    // if (errno < sys_nerr)
    // {
        static_cast<void>(snprintf(buf.data(), 256U, "%s",  strerror(errno)));
        retVal = ara::core::String(", errno: " + std::to_string(errno) + ", " + buf.data());
    // }
    // else
    // {
    //     retVal = ara::core::String(", unknown errno " + std::to_string(errno));
    // }

    return retVal;
}

}  // namespace pipeline
