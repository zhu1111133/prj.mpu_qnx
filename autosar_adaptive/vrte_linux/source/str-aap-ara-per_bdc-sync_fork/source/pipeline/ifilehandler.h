/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_IFILEHANDLER_H
#define PIPELINE_IFILEHANDLER_H

#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/core/string.h"

namespace pipeline
{

enum class ExtnOpenMode : uint8_t;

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
    Open(const ara::core::String& path, const pipeline::ExtnOpenMode openMode) = 0;

    /// @brief Interface to close the file
    /// @return A Result, in case of error, returns a PerErrc
    virtual ara::core::Result<void>
    Close() = 0;

    /// @brief Interface to read up to a defined number of bytes from the file
    /// @param [in] s       char buffer to read bytes into
    /// @return A Result, containing the number of bytes read, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Read(ara::core::Span<char> s) const = 0;

    /// @brief Interface to write text content to the file
    /// @param [in] s       char buffer containing the text content to write to the file
    /// @return A Result, containing the number of bytes written, in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint32_t>
    Write(ara::core::Span<const char> s) const = 0;

    /// @brief Interface to move the current position of the cursor
    /// @param [in] origin  origin for the offset where the cursor is to be moved to
    /// @param [in] offset  number of position bytes to move from the origin
    /// @return A Result, containing the current file position, or in case of error, returns a PerErrc
    virtual ara::core::Result<std::uint64_t>
    Seek(const pipeline::IFileHandler::Origin origin, std::int64_t offset) const = 0;

    /// @brief Interface to flush all modified data of the file
    /// @return A Result, in case of error, returns a PerErrc
    virtual ara::core::Result<void>
    Flush() const = 0;
};

}  // namespace pipeline

#endif  // PIPELINE_IFILEHANDLER_H
