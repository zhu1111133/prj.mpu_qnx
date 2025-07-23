/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_FS_DIRECTORY_ENTRY_H
#define FLATCFG_FS_DIRECTORY_ENTRY_H

#include "entry_view.h"

#include <flatcfg/fs/_os.h>
#include <flatcfg/_export.h>

#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <array>
#include <cstddef>

namespace flatcfg
{
namespace fs
{

/// @brief Holds all information for a directory entry.
class DirectoryEntry
{
public:
    /// @brief Create an entry from its view counterpart.
    static ara::core::Result<DirectoryEntry>
    FromView(DirectoryEntryView view) noexcept;

    /// @brief Copy (and move) constructible.
    DirectoryEntry(const DirectoryEntry&) = default;

    /// @brief Copy (and move) assignable.
    DirectoryEntry&
    operator=(const DirectoryEntry&) = default;

    /// @brief Name of the entry.
    /// @note  Will always be non-empty and null-terminated.
    ara::core::StringView
    name() const noexcept;

    /// @brief Type of the entry.
    FileType
    type() const noexcept;

private:
    /// @brief Create an entry from its view counterpart.
    /// @note  If an error occurs, it is written to resOut and the instance is considered invalid.
    DirectoryEntry(DirectoryEntryView view, ara::core::Result<void> *resOut) noexcept;

    /// @brief Statically sized buffer to hold the entry name.
    std::array<char, _os::MAX_NAME_LENGTH + 1U> m_nameBuffer {};

    /// @brief Size of entry name, not including null-terminator.
    std::size_t m_nameSize {};

    /// @brief Type of the entry.
    FileType m_type {};
};

}  // namespace fs
}  // namespace flatcfg

#endif  // FLATCFG_FS_DIRECTORY_ENTRY_H
