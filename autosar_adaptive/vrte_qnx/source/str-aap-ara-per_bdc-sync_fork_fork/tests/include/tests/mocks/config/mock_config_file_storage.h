/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_FILE_STORAGE_H
#define MOCK_CONFIG_FILE_STORAGE_H

#include "config/file_storage.h"
#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_redundancy.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;

using config::RedundancyGranularity;
using config::StorageUpdateStrategy;

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;

class MockConfigFileStorage
{
public:
    MOCK_METHOD(void, _constructor, (const FsMappingT&, Result<void>&), (noexcept));
    MOCK_METHOD(bool, readable, (), (const, noexcept));
    MOCK_METHOD(bool, writable, (), (const, noexcept));
    MOCK_METHOD(StorageUpdateStrategy, updateStrategy, (), (const, noexcept));
    MOCK_METHOD(RedundancyGranularity, redundancy, (), (const, noexcept));
    MOCK_METHOD(std::uint64_t, maximumAllowedSize, (), (const, noexcept));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const, noexcept));
    MOCK_METHOD(std::uint32_t, maxNumberOfFiles, (), (const, noexcept));
    MOCK_METHOD(StringView, name, (), (const, noexcept));
    MOCK_METHOD(const InstanceSpecifier&, specifier, (), (const, noexcept));
    MOCK_METHOD(Span<const config::RedundancyHandling>, redundancyHandlings, (), (const, noexcept));
    MOCK_METHOD(Optional<config::RedundancyHandling>,
                redundancyHandling,
                (config::RedundancyHandling::Kind),
                (const, noexcept));
    MOCK_METHOD(Span<const StringView>, deploymentUris, (), (const, noexcept));
    MOCK_METHOD(StringView, version, (), (const, noexcept));
    MOCK_METHOD(Span<const config::FileElement>, fileElements, (), (const, noexcept));
    MOCK_METHOD(Optional<config::FileElement>, fileElement, (StringView), (const, noexcept));
};

std::unique_ptr<MockConfigFileStorage> mockConfigFileStoragePtr;

struct ExpectationFieldsConfigFileStorage
{
    Optional<bool> readable;
    Optional<bool> writable;
    Optional<StorageUpdateStrategy> updateStrategy;
    Optional<RedundancyGranularity> redundancy;
    Optional<std::uint64_t> maximumAllowedSize;
    Optional<std::uint32_t> minimumSustainedSize;
    Optional<std::uint32_t> maxNumberOfFiles;
    Optional<StringView> name;
    Optional<InstanceSpecifier> specifier;
    Optional<Span<const config::RedundancyHandling>> redundancyHandlings;
    Optional<Optional<config::RedundancyHandling>> rhMOutOfN;
    Optional<Optional<config::RedundancyHandling>> rhCrc;
    Optional<Optional<config::RedundancyHandling>> rhHash;
    Optional<Span<const StringView>> deploymentUris;
    Optional<StringView> version;
    Optional<Span<const config::FileElement>> fileElements;
    // too complicated to support fileElement
};

#ifndef MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION
    #define MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(mockRef, expectationFields, field, paramsWithParens)                  \
        if ((expectationFields).field.has_value())                                                                          \
        {                                                                                                                   \
            EXPECT_CALL((mockRef), field paramsWithParens).WillRepeatedly(::testing::Return(*((expectationFields).field))); \
        }                                                                                                                   \
        static_assert(true, "");
#endif

void
SetMockExpectations(MockConfigFileStorage& fsConfigMock, const ExpectationFieldsConfigFileStorage& exp) noexcept
{
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, readable, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, writable, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, updateStrategy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, redundancy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, maximumAllowedSize, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, minimumSustainedSize, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, maxNumberOfFiles, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, name, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, redundancyHandlings, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, deploymentUris, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, version, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(fsConfigMock, exp, fileElements, ());

    if (exp.specifier.has_value())
    {
        EXPECT_CALL(fsConfigMock, specifier()).WillRepeatedly(::testing::ReturnRef(*(exp.specifier)));
    }
    if (exp.rhMOutOfN.has_value())
    {
        EXPECT_CALL(fsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(::testing::Return(*(exp.rhMOutOfN)));
    }
    if (exp.rhCrc.has_value())
    {
        EXPECT_CALL(fsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(::testing::Return(*(exp.rhCrc)));
    }
    if (exp.rhHash.has_value())
    {
        EXPECT_CALL(fsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_HASH))
            .WillRepeatedly(::testing::Return(*(exp.rhHash)));
    }
}

namespace config
{

FileStorage::FileStorage(const FsMappingT& mFs, Result<void>& resOut) noexcept
{
    mockConfigFileStoragePtr->_constructor(mFs, resOut);
}

bool
FileStorage::readable() const noexcept
{
    return mockConfigFileStoragePtr->readable();
}

bool
FileStorage::writable() const noexcept
{
    return mockConfigFileStoragePtr->writable();
}

StorageUpdateStrategy
FileStorage::updateStrategy() const noexcept
{
    return mockConfigFileStoragePtr->updateStrategy();
}

RedundancyGranularity
FileStorage::redundancy() const noexcept
{
    return mockConfigFileStoragePtr->redundancy();
}

std::uint64_t
FileStorage::maximumAllowedSize() const noexcept
{
    return mockConfigFileStoragePtr->maximumAllowedSize();
}

std::uint32_t
FileStorage::minimumSustainedSize() const noexcept
{
    return mockConfigFileStoragePtr->minimumSustainedSize();
}

std::uint32_t
FileStorage::maxNumberOfFiles() const noexcept
{
    return mockConfigFileStoragePtr->maxNumberOfFiles();
}

StringView
FileStorage::name() const noexcept
{
    return mockConfigFileStoragePtr->name();
}

const InstanceSpecifier&
FileStorage::specifier() const noexcept
{
    return mockConfigFileStoragePtr->specifier();
}

Span<const RedundancyHandling>
FileStorage::redundancyHandlings() const noexcept
{
    return mockConfigFileStoragePtr->redundancyHandlings();
}

Optional<RedundancyHandling>
FileStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
{
    return mockConfigFileStoragePtr->redundancyHandling(kind);
}

Span<const StringView>
FileStorage::deploymentUris() const noexcept
{
    return mockConfigFileStoragePtr->deploymentUris();
}

StringView
FileStorage::version() const noexcept
{
    return mockConfigFileStoragePtr->version();
}

Span<const FileElement>
FileStorage::fileElements() const noexcept
{
    return mockConfigFileStoragePtr->fileElements();
}

Optional<FileElement>
FileStorage::fileElement(StringView fileName) const noexcept
{
    return mockConfigFileStoragePtr->fileElement(fileName);
}

/// @note In case KVS mock defines this too.
#ifndef MOCK_CONFIG_STORAGE_DEFINITIONS
    #define MOCK_CONFIG_STORAGE_DEFINITIONS

ara::core::StringView
Storage::mainDeploymentUri() const noexcept
{
    // don't call mockPtr, .deploymentUris() is mocked
    return this->deploymentUris().front();
}

bool
operator<(const Storage& lhs, const Storage& rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs.name() < rhs.name();
}

bool
operator<(const Storage& lhs, StringView rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs.name() < rhs;
}

bool
operator<(StringView lhs, const Storage& rhs) noexcept
{
    // don't call mockPtr, .name() is mocked
    return lhs < rhs.name();
}

bool
operator<(const Storage& lhs, const InstanceSpecifier& rhs) noexcept
{
    // don't call mockPtr, .specifier() is mocked
    return lhs.specifier().ToString() < rhs.ToString();
}

bool
operator<(const InstanceSpecifier& lhs, const Storage& rhs) noexcept
{
    // don't call mockPtr, .specifier() is mocked
    return lhs.ToString() < rhs.specifier().ToString();
}

#endif  // MOCK_CONFIG_STORAGE_DEFINITIONS

}  // namespace config

#endif  // MOCK_CONFIG_FILE_STORAGE_H
