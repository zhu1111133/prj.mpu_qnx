/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_KEY_VALUE_STORAGE_H
#define CONFIG_KEY_VALUE_STORAGE_H

#include "data_element.h"
#include "enums.h"
#include "redundancy.h"
#include "storage.h"

#include "_detail/config_factory_fwd.h"
#include "utils/mocked.h"

#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>

#include <cstddef>
#include <cstdint>

// forward declaration of type required for KeyValueStorage declaration
namespace STRFlatBuffer
{
class PersistencyPortPrototypeToKeyValueStorageMapping;
}  // namespace STRFlatBuffer

namespace config
{
/// @brief   Configuration class representing port to key value storage mapping.
/// @details Instance can only be obtained through top level Config class.
class KeyValueStorage : public Storage
{
    // friend helper class so that it can access our private constructor
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class _detail::ConfigFactory;

    // private helper typedef
    using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;

public:
#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit KeyValueStorage(const utils::MockedT&) noexcept : Storage {}
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    KeyValueStorage(const utils::MockedT&, const KvsMappingT& mKvs, ara::core::Result<void>& resOut) noexcept
        : KeyValueStorage(mKvs, resOut)
    { }
#endif

    /// @brief Copy constructor is cheap (class is standard layout type).
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    KeyValueStorage(const KeyValueStorage&) noexcept = default;

    /// @brief Copy assignment operator is cheap (class is standard layout type).
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    KeyValueStorage&
    operator=(const KeyValueStorage&) noexcept = default;

    /// @brief True if underlying interface is RPort or PRPort.
    virtual bool
    readable() const noexcept override;

    /// @brief True if underlying interface is PPort or PRPort.
    virtual bool
    writable() const noexcept override;

    /// @brief Update strategy to apply at storage level.
    virtual StorageUpdateStrategy
    updateStrategy() const noexcept override;

    /// @brief Specify at what granularity redundancy is applied to this storage (if it is applied).
    virtual RedundancyGranularity
    redundancy() const noexcept override;

    /// @brief Maximum allowed size in bytes entire storage can grow to.
    virtual std::uint64_t
    maximumAllowedSize() const noexcept override;

    /// @brief Minimum size in bytes storage should guarantee will be available to users.
    virtual std::uint32_t
    minimumSustainedSize() const noexcept override;

    /// @brief Name of port interface from manifest (i.e. port name).
    virtual ara::core::StringView
    name() const noexcept override;

    /// @brief Instance specifier of port mapping (i.e. "<processName>/<portName>").
    virtual const ara::core::InstanceSpecifier&
    specifier() const noexcept override;

    /// @brief All redundancy handling implementations.
    virtual ara::core::Span<const RedundancyHandling>
    redundancyHandlings() const noexcept override;

    /// @brief Redundancy handling implementation of desired kind if exactly one exists.
    virtual ara::core::Optional<RedundancyHandling>
    redundancyHandling(RedundancyHandling::Kind kind) const noexcept override;

    /// @brief All deployment URIs.
    /// @post  Span is guaranteed to contain at least one element.
    virtual ara::core::Span<const ara::core::StringView>
    deploymentUris() const noexcept override;

    /// @brief Version of storage.
    virtual ara::core::StringView
    version() const noexcept override;

    /// @brief Key-value pairs present in storage at generation time.
    ara::core::Span<const DataElement>
    dataElements() const noexcept;

    /// @brief Key-value pair specified by the key name if it exists in storage at generation time.
    ara::core::Optional<DataElement>
    dataElement(ara::core::StringView keyName) const noexcept;

private:
    /// @brief Constructor can only be accessed by top level Config class.
    KeyValueStorage(const KvsMappingT& mKvs, ara::core::Result<void>& resOut) noexcept;

    // data members
    bool m_readable {};
    bool m_writable {};
    StorageUpdateStrategy m_updateStrategy {};
    RedundancyGranularity m_redundancy {};
    std::uint32_t m_minimumSustainedSize {};
    std::uint64_t m_maximumAllowedSize {};
    // span/view members get put in their own special container, partially out of necessity and partially for performance
    std::size_t m_internalIndex {};
};

}  // namespace config

#endif  // CONFIG_KEY_VALUE_STORAGE_H
