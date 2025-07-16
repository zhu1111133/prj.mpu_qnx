/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_CONTAINER_H
#define PERSISTENCY_PERSISTENCY_CONTAINER_H

#include "persistency_file_storage.h"
#include "persistency_keyvalue_storage.h"

#include "config/file_storage.h"
#include "config/key_value_storage.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/string_view.h>

namespace persistency
{

/// @brief Singleton that holds the FS and KVS for the current application
class PersistencyContainer
{
public:
    // helper typedefs; portName -> storage
    using KvsMapT = ara::core::Map<ara::core::StringView, std::shared_ptr<IPersistencyKvsStorage>, std::less<void>>;
    using FsMapT = ara::core::Map<ara::core::StringView, std::shared_ptr<IPersistencyFileStorage>, std::less<void>>;

    /// @brief Returns the matching KVS for the given configuration
    /// @param[in] kvsConfig Configuration for which the IPersistencyKvsStorage shall be returned
    /// @return Nullopt or IPersistencyKvsStorage belonging to the configuration
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(const config::KeyValueStorage& kvsConfig) noexcept;

    /// @brief Returns the matching KVS for the given port name
    /// @param[in] kvsPortName Port name for which the IPersistencyKvsStorage shall be returned
    /// @return Nullopt or IPersistencyKvsStorage belonging to the port name
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(ara::core::StringView kvsPortName) noexcept;

    /// @brief Returns the matching KVS for the given instance specifier
    /// @param[in] kvsSpecifier Instance specifier for which the IPersistencyKvsStorage shall be returned
    /// @return Nullopt or IPersistencyKvsStorage belonging to the instance specifier
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(const ara::core::InstanceSpecifier& kvsSpecifier) noexcept;

    /// @brief Const reference to underlying map.
    static const KvsMapT&
    getKvsMap() noexcept;

    /// @brief Inserts a KVS into the map, replacing an existing entry if it exists.
    static void
    setKvs(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<IPersistencyKvsStorage>& kvs) noexcept;

    /// @brief Returns the matching FS for the given configuration
    /// @param[in] fsConfig Configuration for which the IPersistencyFileStorage shall be returned
    /// @return Error or IPersistencyFileStorage belonging to the configuration
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(const config::FileStorage& fsConfig) noexcept;

    /// @brief Returns the matching FS for the given port name
    /// @param[in] fsPortName Port name for which the IPersistencyFsStorage shall be returned
    /// @return Error or IPersistencyFsStorage belonging to the port name
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(ara::core::StringView fsPortName) noexcept;

    /// @brief Returns the matching FS for the given instance specifier
    /// @param[in] fsSpecifier Instance specifier for which the IPersistencyFileStorage shall be returned
    /// @return Error or IPersistencyFileStorage belonging to the instance specifier
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(const ara::core::InstanceSpecifier& fsSpecifier) noexcept;

    /// @brief Inserts an FS into the map, replacing an existing entry if it exists.
    static void
    setFs(const config::FileStorage& fsConfig, const std::shared_ptr<IPersistencyFileStorage>& fs) noexcept;

    /// @brief Const reference to underlying map.
    static const FsMapT&
    getFsMap() noexcept;

    /// @brief Clears all internal containers.
    static void
    clear() noexcept;

private:
    /// @brief Map that holds all available KVS for the current application
    static KvsMapT persistencyKvsMap;
    /// @brief Map that holds all available FS for the current application
    static FsMapT persistencyFsMap;

    PersistencyContainer() = default;
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_CONTAINER_H
