/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_CONFIG_H
#define CONFIG_CONFIG_H

#include "file_storage.h"
#include "key_value_storage.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>

namespace config
{
/// @brief   Top level configuration class.
/// @details All other configuration classes can only be obtained through an instance of this class.
class Config
{
public:
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend ara::core::Result<Config>
    getConfig() noexcept;

    /// @brief   Constructor is free (effectively a singleton).
    /// @warning It is a runtime violation (abort) to attempt to use a Config instance obtained via this constructor if
    ///          getConfig() has not successfully returned an instance of Config at least once earlier in the execution
    ///          of the program.
    Config() noexcept;

    /// @brief Copy constructor is almost free since class is empty.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    Config(const Config&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is empty.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    Config&
    operator=(const Config&) noexcept = default;

    /// @brief Base path where Persistency metadata can be found.
    ara::core::StringView
    centralStorageUri() const noexcept;

    /// @brief Get all FileStorages present in configuration available to current process.
    ara::core::Span<const FileStorage>
    fileStorages() const noexcept;

    /// @brief Get all KeyValueStorages present in configuration available to current process.
    ara::core::Span<const KeyValueStorage>
    keyValueStorages() const noexcept;

    /// @brief Get single FileStorage by port name if present in configuration (process name is implicit).
    ara::core::Optional<FileStorage>
    fileStorage(ara::core::StringView portName) const noexcept;

    /// @brief Get single KeyValueStorage by port name if present in configuration (process name is implicit).
    ara::core::Optional<KeyValueStorage>
    keyValueStorage(ara::core::StringView portName) const noexcept;

    /// @brief Get single FileStorage by instance specifier if present in configuration.
    /// @note  Expected format: "<processName>/<portName>".
    ara::core::Optional<FileStorage>
    fileStorage(const ara::core::InstanceSpecifier& instanceSpecifier) const noexcept;

    /// @brief Get single KeyValueStorage by instance specifier if present in configuration.
    /// @note  Expected format: "<processName>/<portName>".
    ara::core::Optional<KeyValueStorage>
    keyValueStorage(const ara::core::InstanceSpecifier& instanceSpecifier) const noexcept;
};

// real declaration of friend declaration from inside class
/// @brief   Getter friend instead of public constructor, for better error handling.
/// @note    Named get* instead of make* to indicate amortized constant execution time (free after first invocation).
/// @details This function will cache its first result, and every subsequent invocation will return the same value.
ara::core::Result<Config>
getConfig() noexcept;

}  // namespace config

#endif  // CONFIG_CONFIG_H
