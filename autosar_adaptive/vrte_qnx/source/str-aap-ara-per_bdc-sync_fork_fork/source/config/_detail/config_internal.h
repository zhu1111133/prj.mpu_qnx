/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_CONFIG_INTERNAL_H
#define CONFIG_DETAIL_CONFIG_INTERNAL_H

#include "config/file_storage.h"
#include "config/key_value_storage.h"

#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

#include <cstddef>
#include <memory>

namespace config
{
namespace _detail
{
/// @brief   Holds the parsed data from the config files loaded from FlatCfg.
/// @details Used so to simplify once-only initialization of config::Config class.
class ConfigInternal
{
public:
    /// @brief Constructs empty instance with no storages.
    ConfigInternal() noexcept = default;

    /// @brief Calls init() and propagates error (if one occurs).
    explicit ConfigInternal(ara::core::Result<void>& resOut) noexcept;

    /// @brief Central Storage URI loaded from MachineMapping.
    /// @note View is guaranteed to be valid and non-empty, sharing the lifetime of the instance.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] ara::core::StringView
    centralStorageUri() const noexcept;

    /// @brief List of FileStorage objects.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] ara::core::Span<const config::FileStorage>
    fsList() const noexcept;

    /// @brief List of KeyValueStorage objects.
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] ara::core::Span<const config::KeyValueStorage>
    kvsList() const noexcept;

    /// @brief Maps FS port name to FileStorage index in list above (process name is implicit).
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] const ara::core::Map<ara::core::StringView, std::size_t>&
    fsIndexMap() const noexcept;

    /// @brief Maps KVS port name to KeyValueStorage index in list above (process name is implicit).
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] const ara::core::Map<ara::core::StringView, std::size_t>&
    kvsIndexMap() const noexcept;

private:
    /// @brief   Loads all relevant data from storage into memory.
    /// @details Calls all load/parse functions in this class, and stores results in global static variables.
    ara::core::Result<void>
    init() noexcept;

    // data members
    ara::core::StringView m_centralStorageUri {};
    ara::core::Map<ara::core::String, std::shared_ptr<const void>> m_swclMap {};
    ara::core::Vector<config::FileStorage> m_fsList {};
    ara::core::Vector<config::KeyValueStorage> m_kvsList {};

    // maps [view of portName in file buffer] -> [index of Storage in list]
    ara::core::Map<ara::core::StringView, std::size_t> m_fsIndexMap {};
    ara::core::Map<ara::core::StringView, std::size_t> m_kvsIndexMap {};
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_CONFIG_INTERNAL_H
