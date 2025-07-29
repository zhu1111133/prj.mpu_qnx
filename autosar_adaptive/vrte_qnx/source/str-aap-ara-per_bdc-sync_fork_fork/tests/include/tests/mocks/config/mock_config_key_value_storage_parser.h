/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_KEY_VALUE_STORAGE_PARSER_H
#define MOCK_CONFIG_KEY_VALUE_STORAGE_PARSER_H

#include "config/_detail/key_value_storage_parser.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::StringView;
using ara::core::Vector;

using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;
using KvsPortT = STRFlatBuffer::PersistencyPortPrototype;
using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using config::RedundancyGranularity;
using config::StorageUpdateStrategy;
using config::_detail::KeyValueStorageSizes;
using config::_detail::Permissions;

using config::DataElement;
using config::RedundancyHandling;

class MockConfigKeyValueStorageParser
{
public:
    MOCK_METHOD((Result<std::pair<Permissions, const KvsInterfaceT*>>), parsePermissionsAndInterface, (const KvsMappingT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StorageUpdateStrategy>, parseUpdateStrategy, (const KvsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<RedundancyGranularity>, parseRedundancyGranularity, (const KvsInterfaceT&, StringView), (const, noexcept));
    MOCK_METHOD(KeyValueStorageSizes, parseSizes, (const KvsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseName, (const KvsMappingT&), (const, noexcept));
    MOCK_METHOD(Result<InstanceSpecifier>, parseSpecifier, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<RedundancyHandling>>, parseRedundancyHandlings, (const KvsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<DataElement>>, parseDataElements, (const KvsPortT&, const KvsInterfaceT&, const KvsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseDeploymentUris, (const KvsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseVersion, (const KvsDeploymentT&, StringView), (const, noexcept));
};

std::unique_ptr<MockConfigKeyValueStorageParser> mockConfigKeyValueStorageParserPtr;

namespace config
{
namespace _detail
{

Result<std::pair<Permissions, const KvsInterfaceT*>>
KeyValueStorageParser::parsePermissionsAndInterface(const KvsMappingT& mKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parsePermissionsAndInterface(mKvs, kvsName);
}

Result<StorageUpdateStrategy>
KeyValueStorageParser::parseUpdateStrategy(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseUpdateStrategy(dKvs, kvsName);
}

Result<RedundancyGranularity>
KeyValueStorageParser::parseRedundancyGranularity(const KvsInterfaceT& iKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseRedundancyGranularity(iKvs, kvsName);
}

KeyValueStorageSizes
KeyValueStorageParser::parseSizes(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseSizes(dKvs, kvsName);
}

Result<StringView>
KeyValueStorageParser::parseName(const KvsMappingT& mKvs) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseName(mKvs);
}

Result<InstanceSpecifier>
KeyValueStorageParser::parseSpecifier(StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseSpecifier(kvsName);
}

Result<Vector<RedundancyHandling>>
KeyValueStorageParser::parseRedundancyHandlings(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseRedundancyHandlings(dKvs, kvsName);
}

Result<Vector<DataElement>>
KeyValueStorageParser::parseDataElements(const KvsPortT& pKvs, const KvsInterfaceT& iKvs, const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseDataElements(pKvs, iKvs, dKvs, kvsName);
}

Result<StringView>
KeyValueStorageParser::parseDeploymentUris(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseDeploymentUris(dKvs, kvsName);
}

Result<StringView>
KeyValueStorageParser::parseVersion(const KvsDeploymentT& dKvs, StringView kvsName) noexcept
{
    return mockConfigKeyValueStorageParserPtr->parseVersion(dKvs, kvsName);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_KEY_VALUE_STORAGE_PARSER_H
