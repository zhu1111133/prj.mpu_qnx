/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/posix_filehandler.h"

#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"

#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstring>

namespace utils
{

using namespace ara::per;

constexpr int FD_UNINITIALISED { -1 };

PosixFileHandler::PosixFileHandler() : IFileHandler {}, m_fd(FD_UNINITIALISED)
{
    CHRONO_MEASUREMENT;
}

PosixFileHandler::PosixFileHandler(const utils::pmr::String& path, const ExtnOpenMode openMode)
    : IFileHandler {}
    , m_fd(FD_UNINITIALISED)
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
PosixFileHandler::Open(const utils::pmr::String& path, const ExtnOpenMode openMode)
{
    CHRONO_MEASUREMENT;

    // Only open a new file descriptor if one isn't already held open in this object
    if (m_fd == FD_UNINITIALISED)
    {
        // Add O_CREAT flag to create the file if it does not exist
        unsigned int bitMaskBuffer { static_cast<unsigned int>(ConvertToPosixOpenFlags(openMode)) |
                                     static_cast<unsigned int>(O_CREAT) };
        const int flags { static_cast<int>(bitMaskBuffer) };

        // Because O_CREAT is set, we also need to set the mode bits for future access to the file
        const mode_t mode { static_cast<mode_t>(S_IRUSR | S_IWUSR) };

        const int fd { ::open(path.c_str(), flags, mode) };
        if (fd == -1)
        {
            ARA_PER_LOG_ERROR() << "failed to open file" << path << ErrnoToStr();
            return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
        }

        ARA_PER_LOG_VERBOSE() << "successfully opened file" << path << " with fd" << fd;
        m_fd = fd;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "failed - a file is already open";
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
        ARA_PER_LOG_ERROR() << "failed - no valid file descriptor";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    if (::close(m_fd) == -1)
    {
        ARA_PER_LOG_ERROR() << "failed to close file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
    }

    ARA_PER_LOG_VERBOSE() << "successfully closed file descriptor" << m_fd;

    // Clear the internally held file descriptor
    m_fd = FD_UNINITIALISED;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Read(ara::core::Span<char> s) const
{
    CHRONO_MEASUREMENT;

    return ReadInternal<char>(s);
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Read(ara::core::Span<uint8_t> s) const
{
    CHRONO_MEASUREMENT;

    return ReadInternal<uint8_t>(s);
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Write(ara::core::Span<const char> s) const
{
    CHRONO_MEASUREMENT;

    return WriteInternal<char>(s);
}

ara::core::Result<std::uint32_t>
PosixFileHandler::Write(ara::core::Span<const uint8_t> s) const
{
    CHRONO_MEASUREMENT;

    return WriteInternal<uint8_t>(s);
}

ara::core::Result<std::uint64_t>
PosixFileHandler::Seek(const utils::IFileHandler::Origin origin, std::int64_t offset) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        ARA_PER_LOG_ERROR() << "failed - no valid file descriptor";
        return ara::core::Result<std::uint64_t>::FromError(PerErrc::kExtInternal);
    }

    // Convert from IFileHandler::Origin to POSIX-style 'whence'
    int whence;
    if (origin == utils::IFileHandler::Origin::kBeginning)
    {
        whence = SEEK_SET;
    }
    else if (origin == utils::IFileHandler::Origin::kCurrent)
    {
        whence = SEEK_CUR;
    }
    else
    {
        whence = SEEK_END;
    }

    const off64_t newOffset { ::lseek64(m_fd, static_cast<off64_t>(offset), whence) };
    if (newOffset == -1)
    {
        ARA_PER_LOG_ERROR() << "failed to reposition file offset for file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<std::uint64_t>::FromError(ConvertErrnoToAraPerError());
    }

    ARA_PER_LOG_VERBOSE() << "successfully repositioned the file offset of file descriptor" << m_fd << "to" << newOffset;

    return ara::core::Result<std::uint64_t>::FromValue(static_cast<std::uint64_t>(newOffset));
}

ara::core::Result<void>
PosixFileHandler::Flush() const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        ARA_PER_LOG_ERROR() << "failed - no valid file descriptor";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Flush all modified data to the disk
    int sync_result;
    do{
        sync_result = ::fsync(m_fd);
        if (sync_result == -1){
            if (EINTR != errno){
                ARA_PER_LOG_ERROR() << "failed to flush file descriptor" << m_fd << ErrnoToStr();
                return ara::core::Result<void>::FromError(ConvertErrnoToAraPerError());
            }
        }
    } while (sync_result == -1);

    ARA_PER_LOG_VERBOSE() << "successfully flushed file descriptor" << m_fd;

    return ara::core::Result<void>::FromValue();
}

ara::core::ErrorCode
PosixFileHandler::ConvertErrnoToAraPerError()
{
    CHRONO_MEASUREMENT;

    ara::core::ErrorCode retVal { PerErrc::kExtInternal };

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

    int convertedMode { O_RDONLY };

    if (static_cast<bool>(mode & ExtnOpenMode::kExtnOut))
    {
        convertedMode = static_cast<bool>(mode & ExtnOpenMode::kExtnIn) ? O_RDWR : O_WRONLY;
    }

    // In addition to read-write permissions, we have the O_APPEND and O_TRUNC flags

    if (static_cast<bool>(mode & ExtnOpenMode::kAppend))
    {
        unsigned int bitMaskBuffer { static_cast<unsigned int>(convertedMode) | static_cast<unsigned int>(O_APPEND) };
        convertedMode = static_cast<int>(bitMaskBuffer);
    }

    if (static_cast<bool>(mode & ExtnOpenMode::kTruncate))
    {
        unsigned int bitMaskBuffer { static_cast<unsigned int>(convertedMode) | static_cast<unsigned int>(O_TRUNC) };
        convertedMode = static_cast<int>(bitMaskBuffer);
    }

    // kAtTheBeginning and kAtTheEnd are ignored, because there are no open modes in POSIX for determinining the
    // position. Instead, we defer that functionality to open()

    return convertedMode;
}

utils::pmr::String
PosixFileHandler::ErrnoToStr()
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    utils::pmr::String retVal { alloc };

    static const uint16_t BUF_SIZE { 256U };

    char buf[BUF_SIZE] {};

    // glibc uses a non-standard POSIX function for strerror_r, where the return type is char* instead of the standard
    // int. See https://linux.die.net/man/3/strerror_r for more details.
#if defined(__GLIBC__)
    char* errorMsg { strerror_r(errno, buf, BUF_SIZE) };
    retVal = utils::pmr::String(", errno: " + ara::core::to_string(errno) + ", " + errorMsg);
#else
    if (strerror_r(errno, buf, BUF_SIZE) == 0)
    {
        retVal = utils::pmr::String(", errno: ");
        retVal += ara::core::to_string(errno);
        retVal += ", ";
        retVal += utils::pmr::String(buf);
    }
    else
    {
        retVal = utils::pmr::String(", Unknown error: ");
        retVal += ara::core::to_string(errno);
    }
#endif  // defined(__GLIBC__)

    return retVal;
}

template <typename T>
ara::core::Result<std::uint32_t>
PosixFileHandler::ReadInternal(ara::core::Span<T> s) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        ARA_PER_LOG_ERROR() << "failed - no valid file descriptor";
        return ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal);
    }

    const ssize_t bytesRead { ::read(m_fd, s.data(), s.size()) };
    if (bytesRead < 0)
    {
        ARA_PER_LOG_ERROR() << "failed to read from file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<std::uint32_t>::FromError(ConvertErrnoToAraPerError());
    }

    ARA_PER_LOG_VERBOSE() << "successfully read" << bytesRead << "bytes from file descriptor" << m_fd;

    // Even if ssize_t is a signed 64 type, casting to u32 is fine because we've checked it's non-negative
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    return ara::core::Result<std::uint32_t>::FromValue(static_cast<std::uint32_t>(bytesRead));
}

template <typename T>
ara::core::Result<std::uint32_t>
PosixFileHandler::WriteInternal(ara::core::Span<const T> s) const
{
    CHRONO_MEASUREMENT;

    // Exit if we have no valid file descriptor
    if (m_fd == FD_UNINITIALISED)
    {
        ARA_PER_LOG_ERROR() << "failed - no valid file descriptor";
        return ara::core::Result<std::uint32_t>::FromError(PerErrc::kExtInternal);
    }

    const ssize_t bytesWritten { ::write(m_fd, s.data(), s.size() * sizeof(T)) };
    if (bytesWritten < 0)
    {
        ARA_PER_LOG_ERROR() << "failed to write to file descriptor" << m_fd << ErrnoToStr();
        return ara::core::Result<std::uint32_t>::FromError(ConvertErrnoToAraPerError());
    }
    else if (static_cast<size_t>(bytesWritten) < s.size())
    {
        ARA_PER_LOG_ERROR() << "failed to write to file descriptor" << m_fd << ", wrote" << bytesWritten
                            << "bytes out of" << s.size();
        return ara::core::Result<std::uint32_t>::FromError(ara::per::PerErrc::kOutOfStorageSpace);
    }

    ARA_PER_LOG_VERBOSE() << "successfully wrote" << bytesWritten << "bytes to file descriptor" << m_fd;

    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    return ara::core::Result<std::uint32_t>::FromValue(static_cast<std::uint32_t>(bytesWritten));
}

}  // namespace utils
