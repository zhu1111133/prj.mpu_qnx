/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_FILE_ELEMENT_H
#define CONFIG_FILE_ELEMENT_H

#include "enums.h"

#include "utils/mocked.h"

#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>

// forward declaration of types required for FileElement declaration
namespace STRFlatBuffer
{
class PersistencyFileElement;
class PersistencyFile;
}  // namespace STRFlatBuffer

namespace config
{
class FileElement
{
    // friend storage class so that it can access our private constructor
    friend class FileStorageInternal;

public:
    /// @brief Constructor to be used when class is mocked.
    explicit FileElement(const utils::MockedT&) noexcept
    { }

    /// @brief Copy constructor is cheap (class is standard layout type).
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    /// @attention Currently QNX is old and doesn't support noexcept here. Add noexcept when supported.
    FileElement(const FileElement&) = default;

    /// @brief Copy assignment operator is cheap (class is standard layout type).
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /// @attention Currently QNX is old and doesn't support noexcept here. Add noexcept when supported.
    FileElement&
    operator=(const FileElement&) = default;

    /// @brief Update strategy to apply at element level.
    ara::core::Optional<ElementUpdateStrategy>
    updateStrategy() const noexcept;

    /// @brief Name of file on file system.
    ara::core::StringView
    name() const noexcept;

    /// @brief URI identifying initial content of file.
    /// @post  Will be nullopt if updateStrategy() == DELETE, but not guaranteed to have a value otherwise.
    ara::core::Optional<ara::core::StringView>
    contentUri() const noexcept;

private:
    // helper typedefs
    using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
    using FileDeploymentT = STRFlatBuffer::PersistencyFile;

    /// @brief Constructor can only be accessed by storage class.
    /// @pre At least one of iFileNullable and dFileNullable is non-null.
    /// @pre All non-null parameters have the same non-null non-empty file name.
    FileElement(const FileInterfaceT* iFileNullable,
                const FileDeploymentT* dFileNullable,
                ara::core::StringView fsName,
                ara::core::Result<void>* resOut) noexcept;

    // data members
    ara::core::StringView m_name;
    ara::core::Optional<ElementUpdateStrategy> m_updateStrategy;
    ara::core::Optional<ara::core::StringView> m_contentUri;
};

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(const FileElement& lhs, const FileElement& rhs) noexcept;

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(const FileElement& lhs, ara::core::StringView rhs) noexcept;

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(ara::core::StringView lhs, const FileElement& rhs) noexcept;

}  // namespace config

#endif  // CONFIG_FILE_ELEMENT_H
