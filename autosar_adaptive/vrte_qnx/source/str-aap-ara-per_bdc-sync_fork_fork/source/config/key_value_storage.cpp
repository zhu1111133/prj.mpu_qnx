/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "key_value_storage.h"

#include "_detail/key_value_storage_parser.h"
#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/vector.h>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief   Basic struct to group KeyValueStorage members that act as views or spans, in order to decrease class size.
/// @details Reasoning is that these types already have a layer of indirection, so how much damage can one more do.
/// @note    All other members will be stored directly in the KeyValueStorage class.
struct KeyValueStorageInternal
{
    StringView name;
    StringView version;
    InstanceSpecifier specifier = InstanceSpecifier("init");  // not default constructible
    Vector<StringView> uris;
    Vector<config::RedundancyHandling> redundancyHandlingList;
    Vector<config::DataElement> dataElementList;
};

/// @brief Holds immutable internal configuration state for all KeyValueStorages.
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "If modify it, the change in data structure will break the current design.", true);
Vector<KeyValueStorageInternal> s_kvsiMutableList {};
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "Reference types are not covered by this rule.", false);
const Vector<KeyValueStorageInternal>& s_kvsiList { s_kvsiMutableList };

}  // namespace

// definitions for declarations from header file
namespace config
{

// RULECHECKER_comment(2, 1, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(1, 1, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
KeyValueStorage::KeyValueStorage(const KvsMappingT& mKvs, Result<void>& resOut) noexcept : Storage {}
{
    using _detail::KeyValueStorageParser;
    using _detail::KeyValueStorageSizes;
    using _detail::Permissions;
    using KvsPortT = STRFlatBuffer::PersistencyPortPrototype;
    using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
    using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

    KeyValueStorageInternal kvsi {};

    // get name first so we can use it in logging
    auto nameRes { KeyValueStorageParser::parseName(mKvs) };
    if (!nameRes.HasValue())
    {
        resOut = Result<void>::FromError(nameRes.Error());
        return;
    }
    kvsi.name = nameRes.Value();

    // check deployment is available
    const KvsDeploymentT* dKvsPtr { mKvs.keyValueStorage() };
    if (dKvsPtr == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsi.name << "] kvsMapping has no deployment";
        resOut = Result<void>::FromError(PerErrc::kExtConfigFieldNotSet);
        return;
    }
    const KvsDeploymentT& dKvs { *dKvsPtr };

    // check port is available
    if (mKvs.iref() == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsi.name << "] kvsMapping has no iref port";
        resOut = Result<void>::FromError(PerErrc::kExtConfigFieldNotSet);
        return;
    }

    const KvsPortT* pKvsPtr { mKvs.iref()->port() };
    if (pKvsPtr == nullptr)
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsi.name << "] kvsMapping has no iref port";
        resOut = Result<void>::FromError(PerErrc::kExtConfigFieldNotSet);
        return;
    }
    const KvsPortT& pKvs { *pKvsPtr };

    // parse r/w permissions and figure out which interface we're using
    auto permsIfacePairRes { KeyValueStorageParser::parsePermissionsAndInterface(mKvs, kvsi.name) };
    if (!permsIfacePairRes.HasValue())
    {
        resOut = Result<void>::FromError(permsIfacePairRes.Error());
        return;
    }
    m_readable = (permsIfacePairRes->first == Permissions::READ_WRITE) || (permsIfacePairRes->first == Permissions::READ);
    m_writable = (permsIfacePairRes->first == Permissions::READ_WRITE) ||
                 (permsIfacePairRes->first == Permissions::WRITE);
    const KvsInterfaceT& iKvs { *permsIfacePairRes->second };

    // parse update strategy
    auto updateStrategyRes { KeyValueStorageParser::parseUpdateStrategy(dKvs, kvsi.name) };
    if (!updateStrategyRes.HasValue())
    {
        resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    m_updateStrategy = updateStrategyRes.Value();

    // parse redundancy granularity
    auto redundancyGranularityRes { KeyValueStorageParser::parseRedundancyGranularity(iKvs, kvsi.name) };
    if (!redundancyGranularityRes.HasValue())
    {
        resOut = Result<void>::FromError(redundancyGranularityRes.Error());
        return;
    }
    m_redundancy = redundancyGranularityRes.Value();

    // parse sizes
    KeyValueStorageSizes sizes { KeyValueStorageParser::parseSizes(dKvs, kvsi.name) };
    m_minimumSustainedSize = sizes.minimumSustainedSize;
    m_maximumAllowedSize = sizes.maximumAllowedSize;

    // parse specifier
    auto specifierRes { KeyValueStorageParser::parseSpecifier(kvsi.name) };
    if (!specifierRes.HasValue())
    {
        resOut = Result<void>::FromError(specifierRes.Error());
        return;
    }
    kvsi.specifier = std::move(specifierRes).Value();

    // parse version
    auto versionRes { KeyValueStorageParser::parseVersion(dKvs, kvsi.name) };
    if (!versionRes.HasValue())
    {
        resOut = Result<void>::FromError(versionRes.Error());
        return;
    }
    kvsi.version = versionRes.Value();

    // parse deployment uris (single uri for now)
    auto urisRes { KeyValueStorageParser::parseDeploymentUris(dKvs, kvsi.name) };
    if (!urisRes.HasValue())
    {
        resOut = Result<void>::FromError(urisRes.Error());
        return;
    }
    kvsi.uris.push_back(urisRes.Value());

    // parse redundancy handling implementations
    auto rhRes { KeyValueStorageParser::parseRedundancyHandlings(dKvs, kvsi.name) };
    if (!rhRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsi.name << "] failed to parse redundancyHandlings";
        resOut = Result<void>::FromError(rhRes.Error());
        return;
    }
    kvsi.redundancyHandlingList = std::move(rhRes).Value();

    // parse data elements
    auto filesRes { KeyValueStorageParser::parseDataElements(pKvs, iKvs, dKvs, kvsi.name) };
    if (!filesRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsi.name << "] failed to parse dataElements";
        resOut = Result<void>::FromError(filesRes.Error());
        return;
    }
    kvsi.dataElementList = std::move(filesRes).Value();

    // success - save internal and get index
    s_kvsiMutableList.emplace_back(std::move(kvsi));
    // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
    m_internalIndex = s_kvsiList.size() - 1U;
}

bool
KeyValueStorage::readable() const noexcept
{
    return m_readable;
}

bool
KeyValueStorage::writable() const noexcept
{
    return m_writable;
}

StorageUpdateStrategy
KeyValueStorage::updateStrategy() const noexcept
{
    return m_updateStrategy;
}

RedundancyGranularity
KeyValueStorage::redundancy() const noexcept
{
    return m_redundancy;
}

std::uint64_t
KeyValueStorage::maximumAllowedSize() const noexcept
{
    return m_maximumAllowedSize;
}

std::uint32_t
KeyValueStorage::minimumSustainedSize() const noexcept
{
    return m_minimumSustainedSize;
}

StringView
KeyValueStorage::name() const noexcept
{
    return s_kvsiList[m_internalIndex].name;
}

const InstanceSpecifier&
KeyValueStorage::specifier() const noexcept
{
    return s_kvsiList[m_internalIndex].specifier;
}

Span<const RedundancyHandling>
KeyValueStorage::redundancyHandlings() const noexcept
{
    return s_kvsiList[m_internalIndex].redundancyHandlingList;
}

Optional<RedundancyHandling>
KeyValueStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62781: This initialization has been changed to Braced-initialization {}
    auto isKind { [=](const RedundancyHandling& rh) noexcept -> bool {
        return rh.kind() == kind;
    } };

    // check kind exists
    auto rhs { redundancyHandlings() };
    auto it1 { std::find_if(rhs.begin(), rhs.end(), isKind) };
    bool foundOnce { (it1 != rhs.end()) };

    // check kind doesn't exist twice
    if (foundOnce)
    {
        auto it2 { std::find_if(std::next(it1), rhs.end(), isKind) };
        foundOnce = (it2 == rhs.end());
    }

    if (foundOnce)
    {
        return *it1;
    }
    else
    {
        return ara::core::nullopt;
    }
}

Span<const StringView>
KeyValueStorage::deploymentUris() const noexcept
{
    return s_kvsiList[m_internalIndex].uris;
}

StringView
KeyValueStorage::version() const noexcept
{
    return s_kvsiList[m_internalIndex].version;
}

Span<const DataElement>
KeyValueStorage::dataElements() const noexcept
{
    return s_kvsiList[m_internalIndex].dataElementList;
}

Optional<DataElement>
KeyValueStorage::dataElement(StringView keyName) const noexcept
{
    auto begin { s_kvsiList[m_internalIndex].dataElementList.begin() };
    auto end { s_kvsiList[m_internalIndex].dataElementList.end() };

    auto it { std::find_if(begin, end, [=](const DataElement& dataElement) noexcept -> bool {
        return dataElement.key() == keyName;
    }) };

    if (it != end)
    {
        return *it;
    }
    else
    {
        return ara::core::nullopt;
    }
}

}  // namespace config
