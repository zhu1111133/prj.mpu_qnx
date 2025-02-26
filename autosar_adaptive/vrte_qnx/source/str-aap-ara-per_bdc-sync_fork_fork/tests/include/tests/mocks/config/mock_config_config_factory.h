/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_CONFIG_FACTORY_H
#define MOCK_CONFIG_CONFIG_FACTORY_H

#include "config/_detail/config_factory.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Result;
using ara::core::StringView;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

using RhT = STRFlatBuffer::PersistencyRedundancyHandling;

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;

class MockConfigConfigFactory
{
public:
    MOCK_METHOD(Result<config::DataElement>,
                CreateDataElement,
                (const DataRequiredComSpecT*, const DataInterfaceT*, const DataDeploymentT*, StringView),
                (noexcept));
    MOCK_METHOD(Result<config::FileElement>,
                CreateFileElement,
                (const FileInterfaceT*, const FileDeploymentT*, StringView),
                (noexcept));
    MOCK_METHOD(Result<config::RedundancyHandling>, CreateRedundancyHandling, (const RhT&, StringView), (noexcept));
    MOCK_METHOD(Result<config::FileStorage>, CreateFileStorage, (const FsMappingT&), (noexcept));
    MOCK_METHOD(Result<config::KeyValueStorage>, CreateKeyValueStorage, (const KvsMappingT&), (noexcept));
};

std::unique_ptr<MockConfigConfigFactory> mockConfigConfigFactoryPtr;

namespace config
{
namespace _detail
{

Result<DataElement>
ConfigFactory::CreateDataElement(const DataRequiredComSpecT* rcsDataNullable,
                                 const DataInterfaceT* iDataNullable,
                                 const DataDeploymentT* dDataNullable,
                                 StringView kvsName) noexcept
{
    return mockConfigConfigFactoryPtr->CreateDataElement(rcsDataNullable, iDataNullable, dDataNullable, kvsName);
}

Result<FileElement>
ConfigFactory::CreateFileElement(const FileInterfaceT* iFileNullable,
                                 const FileDeploymentT* dFileNullable,
                                 StringView fsName) noexcept
{
    return mockConfigConfigFactoryPtr->CreateFileElement(iFileNullable, dFileNullable, fsName);
}

Result<RedundancyHandling>
ConfigFactory::CreateRedundancyHandling(const RhT& prh, StringView storageName) noexcept
{
    return mockConfigConfigFactoryPtr->CreateRedundancyHandling(prh, storageName);
}

Result<FileStorage>
ConfigFactory::CreateFileStorage(const FsMappingT& mFs) noexcept
{
    return mockConfigConfigFactoryPtr->CreateFileStorage(mFs);
}

Result<KeyValueStorage>
ConfigFactory::CreateKeyValueStorage(const KvsMappingT& mKvs) noexcept
{
    return mockConfigConfigFactoryPtr->CreateKeyValueStorage(mKvs);
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_CONFIG_FACTORY_H
