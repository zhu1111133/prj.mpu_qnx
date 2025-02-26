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

    /// @brief     Checks if the KVS for the given instance specifier is a configured storage, it also checks if the
    ///            instance exists in persistencyKvsMap
    /// @param[in] kvsSpecifier Instance specifier of the KVS for which the check shall be done
    /// @return    true if the given KVS is a configured storage and the instance exists in persistencyKvsMap, false otherwise
    static bool
    containsKvs(const ara::core::InstanceSpecifier& kvsSpecifier) noexcept;

    /// @brief     Returns the matching KVS for the given configuration
    /// @param[in] kvsConfig Configuration for which the IPersistencyKvsStorage shall be returned
    /// @return    IPersistencyKvsStorage belonging to the configuration or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(const config::KeyValueStorage& kvsConfig) noexcept;

    /// @brief     Returns the matching KVS for the given port name
    /// @param[in] kvsPortName Port name for which the IPersistencyKvsStorage shall be returned
    /// @return    IPersistencyKvsStorage belonging to the port name or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(ara::core::StringView kvsPortName) noexcept;

    /// @brief     Returns the matching KVS for the given instance specifier
    /// @param[in] kvsSpecifier Instance specifier for which the IPersistencyKvsStorage shall be returned
    /// @return    IPersistencyKvsStorage belonging to the instance specifier or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(const ara::core::InstanceSpecifier& kvsSpecifier) noexcept;

    /// @brief     Returns the matching KVS for the given KvsImpl shared pointer
    /// @param[in] kvsImpl KvsImpl shared pointer for which the IPersistencyKvsStorage shall be returned
    /// @return    IPersistencyKvsStorage belonging to the KvsImpl or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyKvsStorage>>
    getKvs(const std::shared_ptr<void> kvsImpl) noexcept;

    /// @brief  Get const reference to underlying map
    /// @return Const reference to persistencyKvsMap, which holds all available key/value storages for the current application
    static const KvsMapT&
    getKvsMap() noexcept;

    /// @brief Inserts a KVS into the map, replacing an existing entry if it exists.
    static ara::core::Result<void>
    setKvs(const config::KeyValueStorage& kvsConfig, const std::shared_ptr<IPersistencyKvsStorage>& kvs) noexcept;

    /// @brief     Checks if the FS for the given instance specifier is a configured storage, it also checks if the
    ///            instance exists in persistencyFsMap
    /// @param[in] fsSpecifier Instance specifier of the FS for which the check shall be done
    /// @return    true if the given FS is a configured storage and the instance exists in persistencyFsMap, false otherwise
    static bool
    containsFs(const ara::core::InstanceSpecifier& fsSpecifier) noexcept;

    /// @brief     Returns the matching FS for the given configuration
    /// @param[in] fsConfig Configuration for which the IPersistencyFileStorage shall be returned
    /// @return    IPersistencyFileStorage belonging to the configuration or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(const config::FileStorage& fsConfig) noexcept;

    /// @brief     Returns the matching FS for the given port name
    /// @param[in] fsPortName Port name for which the IPersistencyFsStorage shall be returned
    /// @return    IPersistencyFsStorage belonging to the port name or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(ara::core::StringView fsPortName) noexcept;

    /// @brief     Returns the matching FS for the given instance specifier
    /// @param[in] fsSpecifier Instance specifier for which the IPersistencyFileStorage shall be returned
    /// @return    IPersistencyFileStorage belonging to the instance specifier or 'nullopt' in case of failure
    static ara::core::Optional<std::shared_ptr<IPersistencyFileStorage>>
    getFs(const ara::core::InstanceSpecifier& fsSpecifier) noexcept;

    /// @brief Inserts an FS into the map, replacing an existing entry if it exists.
    static ara::core::Result<void>
    setFs(const config::FileStorage& fsConfig, const std::shared_ptr<IPersistencyFileStorage>& fs) noexcept;

    /// @brief  Get const reference to underlying map
    /// @return Const reference to persistencyFsMap, which holds all available file storages for the current application
    static const FsMapT&
    getFsMap() noexcept;

    /// @brief Clears all internal containers
    static void
    clear() noexcept;

private:
    // Map that holds all available KVS for the current application
    static KvsMapT&
    persistencyKvsMap() noexcept;

    // Map that holds all available FS for the current application
    static FsMapT&
    persistencyFsMap() noexcept;

    // Default constructor
    PersistencyContainer() = default;
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_CONTAINER_H
