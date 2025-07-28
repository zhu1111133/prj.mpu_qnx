/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_FILE_STORAGE_PARSER_H
#define MOCK_CONFIG_FILE_STORAGE_PARSER_H

#include "config/_detail/file_storage_parser.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::StringView;
using ara::core::Vector;

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

using config::RedundancyGranularity;
using config::StorageUpdateStrategy;
using config::_detail::FileStorageSizes;
using config::_detail::Permissions;

using config::FileElement;
using config::RedundancyHandling;

class MockConfigFileStorageParser
{
public:
    MOCK_METHOD((Result<std::pair<Permissions, const FsInterfaceT*>>), parsePermissionsAndInterface, (const FsMappingT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StorageUpdateStrategy>, parseUpdateStrategy, (const FsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<RedundancyGranularity>, parseRedundancyGranularity, (const FsInterfaceT&, StringView), (const, noexcept));
    MOCK_METHOD(FileStorageSizes, parseSizes, (const FsInterfaceT&, const FsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseName, (const FsMappingT&), (const, noexcept));
    MOCK_METHOD(Result<InstanceSpecifier>, parseSpecifier, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<RedundancyHandling>>, parseRedundancyHandlings, (const FsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<FileElement>>, parseFileElements, (const FsInterfaceT&, const FsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseDeploymentUris, (const FsDeploymentT&, StringView), (const, noexcept));
    MOCK_METHOD(Result<StringView>, parseVersion, (const FsDeploymentT&, StringView), (const, noexcept));
};

std::unique_ptr<MockConfigFileStorageParser> mockConfigFileStorageParserPtr;

namespace config
{
namespace _detail
{

Result<std::pair<Permissions, const FsInterfaceT*>>
FileStorageParser::parsePermissionsAndInterface(const FsMappingT& mFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parsePermissionsAndInterface(mFs, fsName);
}

Result<StorageUpdateStrategy>
FileStorageParser::parseUpdateStrategy(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseUpdateStrategy(dFs, fsName);
}

Result<RedundancyGranularity>
FileStorageParser::parseRedundancyGranularity(const FsInterfaceT& iFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseRedundancyGranularity(iFs, fsName);
}

FileStorageSizes
FileStorageParser::parseSizes(const FsInterfaceT& iFs, const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseSizes(iFs, dFs, fsName);
}

Result<StringView>
FileStorageParser::parseName(const FsMappingT& mFs) noexcept
{
    return mockConfigFileStorageParserPtr->parseName(mFs);
}

Result<InstanceSpecifier>
FileStorageParser::parseSpecifier(ara::core::StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseSpecifier(fsName);
}

Result<Vector<RedundancyHandling>>
FileStorageParser::parseRedundancyHandlings(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseRedundancyHandlings(dFs, fsName);
}

Result<Vector<FileElement>>
FileStorageParser::parseFileElements(const FsInterfaceT& iFs, const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseFileElements(iFs, dFs, fsName);
}

Result<StringView>
FileStorageParser::parseDeploymentUris(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseDeploymentUris(dFs, fsName);
}

Result<StringView>
FileStorageParser::parseVersion(const FsDeploymentT& dFs, StringView fsName) noexcept
{
    return mockConfigFileStorageParserPtr->parseVersion(dFs, fsName);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_FILE_STORAGE_PARSER_H
