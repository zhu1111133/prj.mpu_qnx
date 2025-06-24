/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_FS_DIRECTORY_HANDLE_H
#define FLATCFG_FS_DIRECTORY_HANDLE_H

#include "entry_view.h"

#include <flatcfg/fs/_os.h>
#include <flatcfg/_export.h>

#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <cstddef>

namespace flatcfg
{
namespace fs
{

/// @brief Thin wrapper around an OS specific directory handle type.
class DirectoryHandle
{
public:
    /// @brief Create a handle from the directory referenced by the path.
    /// @pre   The directory path is null-terminated.
    static ara::core::Result<DirectoryHandle>
    FromPath(ara::core::StringView directoryPath) noexcept;

    /// @brief Check if a path references a directory.
    /// @pre   The path is null-terminated.
    static ara::core::Result<bool>
    isDirectoryPath(ara::core::StringView path) noexcept;

    /// @brief Close the underlying native handle.
    ~DirectoryHandle() noexcept;

    /// @brief Move constructible.
    /// @note  The moved-from handle is closed. Calling a member function on it
    ///        will return an error.
    DirectoryHandle(DirectoryHandle&& other) noexcept;

    /// @brief Move assignable.
    /// @note  The moved-from handle is closed. Calling a member function on it
    ///        will return an error.
    DirectoryHandle&
    operator=(DirectoryHandle&& other) noexcept;

    /// @brief Read one or more directory entries in an OS specific format into
    ///        the buffer provided.
    /// @warning This format might be specific to kernel API functions, and differ
    ///          from common userspace formats (e.g. userspace dirent type).
    /// @pre The buffer size must be greater than or equal to the block size
    ///      associated with the directory.
    /// @note This function will only write complete entries into the buffer.
    /// @returns The number of bytes copied into the buffer. Zero bytes means
    ///          that there are no more entries, equivalent to EOF.
    ara::core::Result<std::size_t>
    readEntriesIntoBuffer(ara::core::Span<char> outputBuffer) const noexcept;

    /// @brief Parse a single entry from a buffer in the format written using
    ///        readEntriesIntoBuffer.
    /// @warning This format might be specific to kernel API functions, and differ
    ///          from common userspace formats (e.g. userspace dirent type).
    /// @pre The buffer points to the start of a complete entry created by
    ///      readEntriesIntoBuffer, with no alignment requirement on the entry.
    ara::core::Result<DirectoryEntryView>
    parseEntryFromBuffer(ara::core::Span<const char> buffer) const noexcept;

private:
    /// @brief Creates a handle for the directory referenced by the path.
    /// @note  If an error occurs, it is written to resOut, and the instance is considered invalid.
    /// @pre   The directory path is null-terminated.
    DirectoryHandle(ara::core::StringView directoryPath, ara::core::Result<void> *resOut) noexcept;

    /// @brief The underlying native handle.
    ara::core::Optional<_os::DirHandleT> m_handleOpt {};

    /// @brief Owned copy of the directory path.
    /// @note  Necessary because QNX doesn't properly implement fstatat.
    ara::core::String m_directoryPath {};
};

}  // namespace fs
}  // namespace flatcfg

#endif  // FLATCFG_FS_DIRECTORY_HANDLE_H
