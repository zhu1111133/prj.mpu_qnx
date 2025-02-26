/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_POSIXFILEHANDLER_H
#define UTILS_POSIXFILEHANDLER_H

#include "utils/ifilehandler.h"
#include "utils/pmr.h"

namespace utils
{
/// @brief   PosixFileHandler - provides a wrapper for file control and manipulation functions on a POSIX system
/// @details This class uses a file descriptor referring to a file opened by a call to open(), which can then be used to
///          make subsequent system calls via the other member functions. The file descriptor is stored internally.
class PosixFileHandler final : public IFileHandler
{
public:
    /// @brief Constructor
    PosixFileHandler();

    /// @brief Constructor with params, calls open() directly
    /// @param[in] path     path to the file on the file system
    /// @param[in] openMode open mode to use for opening the file
    PosixFileHandler(const utils::pmr::String& path, const ExtnOpenMode openMode);

    /// @brief Destructor
    ~PosixFileHandler() override;

    // rule of five
    // no copy, no move to prevent slicing
    PosixFileHandler(const PosixFileHandler&) = delete;
    PosixFileHandler&
    operator=(const PosixFileHandler&) = delete;
    PosixFileHandler(PosixFileHandler&&) = delete;
    PosixFileHandler&
    operator=(PosixFileHandler&&) = delete;

    /// @brief   Opens the file and generates a file descriptor using the POSIX API open()
    /// @param[in] path     path to the file on the file system
    /// @param[in] openMode open mode to use for opening the file
    /// @details If a file has been previously opened, but not closed, the call to this function fails.
    ///          Documentation for open: https://man7.org/linux/man-pages/man2/open.2.html
    /// @return A Result, in case of error, returns a PerErrc
    ara::core::Result<void>
    Open(const utils::pmr::String& path, const ExtnOpenMode openMode) override;

    /// @brief   Closes the file's file descriptor using the POSIX API close()
    /// @details After this call, the internal file descriptor no longer refers to any file on the system, and is
    /// cleared.
    ///          Documentation for close: https://man7.org/linux/man-pages/man2/close.2.html
    /// @return A Result, in case of error, returns a PerErrc
    ara::core::Result<void>
    Close() override;

    /// @brief   Reads content from the file using the POSIX API read()
    /// @details Attempts to read bytes up to the given length from the file. The current position is moved accordingly.
    /// The number of bytes read can be 0, which indicates either an empty file or EOF.
    ///          Documentation for read: https://man7.org/linux/man-pages/man2/read.2.html
    /// @param [out] s      buffer to store the read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    ara::core::Result<std::uint32_t>
    Read(ara::core::Span<char> s) const override;

    /// @brief   Reads content from the file using the POSIX API read()
    /// @details Attempts to read bytes up to the given length from the file. The current position is moved accordingly.
    /// The number of bytes read can be 0, which indicates either an empty file or EOF.
    ///          Documentation for read: https://man7.org/linux/man-pages/man2/read.2.html
    /// @param [out] s      buffer to store the read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    ara::core::Result<std::uint32_t>
    Read(ara::core::Span<uint8_t> s) const override;

    /// @brief   Writes the given content to the file using the POSIX API write()
    /// @details Documentation for write: https://man7.org/linux/man-pages/man2/write.2.html
    /// @param [in] s       buffer containing the bytes to write
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    ara::core::Result<std::uint32_t>
    Write(ara::core::Span<const char> s) const override;

    /// @brief   Writes the given content to the file using the POSIX API write()
    /// @details Documentation for write: https://man7.org/linux/man-pages/man2/write.2.html
    /// @param [in] s       buffer containing the bytes to write
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    ara::core::Result<std::uint32_t>
    Write(ara::core::Span<const uint8_t> s) const override;

    /// @brief   Moves the current position using the POSIX API lseek64()
    /// @details lseek64 allows writing beyond EOF. It is the responsibility of the caller to make sure the position
    /// stays within the limits of the file.
    ///          Documentation for lseek64: https://man7.org/linux/man-pages/man2/lseek64.2.html
    /// @param [in] origin  origin for the offset where the cursor is to be moved to
    /// @param [in] offset  number of position bytes to move from the origin
    /// @return A Result, containing the current file position, or in case of error, returns a PerErrc
    ara::core::Result<std::uint64_t>
    Seek(const utils::IFileHandler::Origin origin, std::int64_t offset) const override;

    /// @brief   Transfers (flushes) all modified data for the file to the disk using the POSIX API fsync()
    /// @details Documentation for fsync: https://man7.org/linux/man-pages/man2/fsync.2.html
    /// @return A Result, in case of error, returns a PerErrc
    ara::core::Result<void>
    Flush() const override;

private:
    /// @brief   Converts the current errno error to an equivalent error of type PerErrc
    /// @return PerErrc error code matching the current errno error
    static ara::core::ErrorCode
    ConvertErrnoToAraPerError();

    /// @brief   Converts the given file open mode to POSIX open flags
    /// @param [in] mode    file open mode to convert
    /// @return POSIX open flag value
    static int
    ConvertToPosixOpenFlags(const ExtnOpenMode mode);

    /// @brief   Reads content from the file using the POSIX API read()
    /// @details Attempts to read bytes up to the given length from the file. The current position is moved accordingly.
    /// The number of bytes read can be 0, which indicates either an empty file or EOF.
    ///          Documentation for read: https://man7.org/linux/man-pages/man2/read.2.html
    /// @param [out] s      buffer to store the read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    template <typename T>
    ara::core::Result<std::uint32_t>
    ReadInternal(ara::core::Span<T> s) const;

    /// @brief   Writes the given content to the file using the POSIX API write()
    /// @details Documentation for write: https://man7.org/linux/man-pages/man2/write.2.html
    /// @param [in] s       buffer containing the bytes to write
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    template <typename T>
    ara::core::Result<std::uint32_t>
    WriteInternal(ara::core::Span<const T> s) const;

    /// @brief   Converts the current errno value to a meaningful error String
    /// @return meaningful error String
    static utils::pmr::String
    ErrnoToStr();

    int m_fd;
};

}  // namespace utils

#endif  // UTILS_POSIXFILEHANDLER_H
