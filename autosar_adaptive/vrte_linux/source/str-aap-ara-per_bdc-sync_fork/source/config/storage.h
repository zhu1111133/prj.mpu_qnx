/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_STORAGE_H
#define CONFIG_STORAGE_H

#include "enums.h"
#include "redundancy.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>

#include <cstdint>

namespace config
{
/// @brief Abstract base class for FileStorage and KeyValueStorage.
class Storage
{
public:
    /// @brief Virtual destructor.
    virtual ~Storage() noexcept = default;

    /// @brief True if underlying interface is RPort or PRPort.
    virtual bool
    readable() const noexcept = 0;

    /// @brief True if underlying interface is PPort or PRPort.
    virtual bool
    writable() const noexcept = 0;

    /// @brief Update strategy to apply at storage level.
    virtual StorageUpdateStrategy
    updateStrategy() const noexcept = 0;

    /// @brief Specify at what granularity redundancy is applied to this storage (if it is applied).
    virtual RedundancyGranularity
    redundancy() const noexcept = 0;

    /// @brief Maximum allowed size in bytes entire storage can grow to.
    virtual std::uint64_t
    maximumAllowedSize() const noexcept = 0;

    /// @brief Minimum size in bytes storage should guarantee will be available to users.
    virtual std::uint32_t
    minimumSustainedSize() const noexcept = 0;

    /// @brief Name of port interface from manifest (i.e. port name).
    virtual ara::core::StringView
    name() const noexcept = 0;

    /// @brief Instance specifier of port mapping (i.e. "<processName>/<portName>").
    virtual const ara::core::InstanceSpecifier&
    specifier() const noexcept = 0;

    /// @brief All redundancy handling implementations.
    virtual ara::core::Span<const RedundancyHandling>
    redundancyHandlings() const noexcept = 0;

    /// @brief Redundancy handling implementation of desired kind if exactly one exists.
    virtual ara::core::Optional<RedundancyHandling>
    redundancyHandling(RedundancyHandling::Kind kind) const noexcept = 0;

    /// @brief All deployment URIs.
    /// @post  Span is guaranteed to contain at least one element.
    virtual ara::core::Span<const ara::core::StringView>
    deploymentUris() const noexcept = 0;

    /// @brief First element in deploymentUris().
    ara::core::StringView
    mainDeploymentUri() const noexcept;

    /// @brief Version of storage.
    virtual ara::core::StringView
    version() const noexcept = 0;
};

/// @brief Comparison operator so that storage can be used as a key in ordered associative containers.
bool
operator<(const Storage& lhs, const Storage& rhs) noexcept;

/// @brief Comparison operator so that storage can be used as a key in ordered associative containers.
bool
operator<(const Storage& lhs, ara::core::StringView rhs) noexcept;

/// @brief Comparison operator so that storage can be used as a key in ordered associative containers.
bool
operator<(ara::core::StringView lhs, const Storage& rhs) noexcept;

/// @brief Comparison operator so that storage can be used as a key in ordered associative containers.
bool
operator<(const Storage& lhs, const ara::core::InstanceSpecifier& rhs) noexcept;

/// @brief Comparison operator so that storage can be used as a key in ordered associative containers.
bool
operator<(const ara::core::InstanceSpecifier& lhs, const Storage& rhs) noexcept;

}  // namespace config

#endif  // CONFIG_STORAGE_H
