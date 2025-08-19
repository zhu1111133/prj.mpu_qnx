/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_IFILEHANDLER_H
#define UTILS_IFILEHANDLER_H

#include "ara/per/file_storage.h"
#include "utils/pmr.h"

#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/core/string.h"

namespace utils
{

// Extended open mode
enum class ExtnOpenMode : uint8_t
{
    // Modes from ara::per::OpenMode
    kAtTheBeginning = 1U << 0U,  // Sets the seek position to the beginning of the file
    kAtTheEnd = 1U << 1U,        // Sets the seek position to the end of the file
    kTruncate = 1U << 2U,        // Removes existing content when the file is opened
    kAppend = 1U << 3U,          // Appends to the end

    // Extended modes
    kExtnIn = 1U << 4U,   // Open for reading
    kExtnOut = 1U << 5U,  // Open for writing
    kBinary = 1U << 6U,   // Open in binary mode
};

inline utils::ExtnOpenMode
ToExtnOpenMode(const ara::per::OpenMode& openMode) noexcept
{
    // Simply cast OpenMode to ExtnOpenMode, because the first 4 bytes should be identical
    return static_cast<utils::ExtnOpenMode>(openMode);
}

constexpr ExtnOpenMode
operator|(ExtnOpenMode left, ExtnOpenMode right) noexcept
{
    return ExtnOpenMode(static_cast<uint8_t>(left) | static_cast<uint8_t>(right));
}

constexpr ExtnOpenMode
operator&(ExtnOpenMode left, ExtnOpenMode right) noexcept
{
    return ExtnOpenMode(static_cast<uint8_t>(left) & static_cast<uint8_t>(right));
}

constexpr ExtnOpenMode
operator~(const ExtnOpenMode mode)
{
    return static_cast<ExtnOpenMode>(~static_cast<uint8_t>(mode));
}

/// @brief IFileHandler - provides an abstract interface to file controls on a filesystem
///
/// @details This interface is implementation-agnostic, and is intended to be derived by classes implementing wrapper
/// functions for file read/write operations for a single file.
class IFileHandler
{
public:
    enum class Origin : std::uint32_t
    {
        kBeginning = 0,
        kCurrent = 1,
        kEnd = 2
    };

    IFileHandler() = default;
    virtual ~IFileHandler() = default;
    IFileHandler(const IFileHandler&) = delete;
    IFileHandler&
    operator=(const IFileHandler&) = delete;
    IFileHandler(IFileHandler&&) = delete;
    IFileHandler&
    operator=(IFileHandler&&) = delete;

    /// @brief Interface to open the file
    /// @param[in] path     path to the file on the file system
    /// @param[in] openMode open mode to use for opening the file
    /// @return A Result, in case of error, returns a PerErrc
    virtual ara::core::Result<void>
    Open(const utils::pmr::String& path, const utils::ExtnOpenMode openMode) = 0;

    /// @brief Interface to close the file
    /// @return A Result, in case of error, returns a PerErrc
    virtual ara::core::Result<void>
    Close() = 0;

    /// @brief Interface to read up to a defined number of bytes from the file
    /// @param [in] s       char buffer to read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Read(ara::core::Span<char> s) const = 0;

    /// @brief Interface to read up to a defined number of bytes from the file
    /// @param [in] s       uint8_t buffer to read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Read(ara::core::Span<uint8_t> s) const = 0;

    /// @brief Interface to write text content to the file
    /// @param [in] s       char buffer containing the text content to write to the file
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Write(ara::core::Span<const char> s) const = 0;

    /// @brief Interface to write text content to the file
    /// @param [in] s       uint8_t buffer containing the text content to write to the file
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Write(ara::core::Span<const uint8_t> s) const = 0;

    /// @brief Interface to move the current position of the cursor
    /// @param [in] origin  origin for the offset where the cursor is to be moved to
    /// @param [in] offset  number of position bytes to move from the origin
    /// @return A Result, containing the current file position, or in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint64_t>
    Seek(const utils::IFileHandler::Origin origin, std::int64_t offset) const = 0;

    /// @brief Interface to flush all modified data of the file
    /// @return A Result, in case of error, returns a PerErrc
    virtual ara::core::Result<void>
    Flush() const = 0;
};

}  // namespace utils

#endif  // UTILS_IFILEHANDLER_H
