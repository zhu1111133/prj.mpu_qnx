/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_KEY_VALUE_STORAGE
#define MOCK_CONFIG_KEY_VALUE_STORAGE

#include "config/key_value_storage.h"
#include "tests/mocks/config/mock_config_data_element.h"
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

using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;

class MockConfigKeyValueStorage
{
public:
    MOCK_METHOD(void, _constructor, (const KvsMappingT&, Result<void>&), (noexcept));
    MOCK_METHOD(bool, readable, (), (const, noexcept));
    MOCK_METHOD(bool, writable, (), (const, noexcept));
    MOCK_METHOD(StorageUpdateStrategy, updateStrategy, (), (const, noexcept));
    MOCK_METHOD(RedundancyGranularity, redundancy, (), (const, noexcept));
    MOCK_METHOD(std::uint64_t, maximumAllowedSize, (), (const, noexcept));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const, noexcept));
    MOCK_METHOD(StringView, name, (), (const, noexcept));
    MOCK_METHOD(const InstanceSpecifier&, specifier, (), (const, noexcept));
    MOCK_METHOD(Span<const config::RedundancyHandling>, redundancyHandlings, (), (const, noexcept));
    MOCK_METHOD(Optional<config::RedundancyHandling>,
                redundancyHandling,
                (config::RedundancyHandling::Kind),
                (const, noexcept));
    MOCK_METHOD(Span<const StringView>, deploymentUris, (), (const, noexcept));
    MOCK_METHOD(StringView, version, (), (const, noexcept));
    MOCK_METHOD(Span<const config::DataElement>, dataElements, (), (const, noexcept));
    MOCK_METHOD(Optional<config::DataElement>, dataElement, (StringView), (const, noexcept));
};

std::unique_ptr<MockConfigKeyValueStorage> mockConfigKeyValueStoragePtr;

struct ExpectationFieldsConfigKeyValueStorage
{
    Optional<bool> readable;
    Optional<bool> writable;
    Optional<StorageUpdateStrategy> updateStrategy;
    Optional<RedundancyGranularity> redundancy;
    Optional<std::uint64_t> maximumAllowedSize;
    Optional<std::uint32_t> minimumSustainedSize;
    Optional<StringView> name;
    Optional<InstanceSpecifier> specifier;
    Optional<Span<const config::RedundancyHandling>> redundancyHandlings;
    Optional<Optional<config::RedundancyHandling>> rhMOutOfN;
    Optional<Optional<config::RedundancyHandling>> rhCrc;
    Optional<Optional<config::RedundancyHandling>> rhHash;
    Optional<Span<const StringView>> deploymentUris;
    Optional<StringView> version;
    Optional<Span<const config::DataElement>> dataElements;
    // too complicated to support dataElement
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
SetMockExpectations(MockConfigKeyValueStorage& kvsConfigMock, const ExpectationFieldsConfigKeyValueStorage& exp) noexcept
{
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, readable, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, writable, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, updateStrategy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, redundancy, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, maximumAllowedSize, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, minimumSustainedSize, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, name, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, redundancyHandlings, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, deploymentUris, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, version, ());
    MOCK_CONFIG_CONDITIONALLY_SET_EXPECTATION(kvsConfigMock, exp, dataElements, ());

    if (exp.specifier.has_value())
    {
        EXPECT_CALL(kvsConfigMock, specifier()).WillRepeatedly(::testing::ReturnRef(*(exp.specifier)));
    }
    if (exp.rhMOutOfN.has_value())
    {
        EXPECT_CALL(kvsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
            .WillRepeatedly(::testing::Return(*(exp.rhMOutOfN)));
    }
    if (exp.rhCrc.has_value())
    {
        EXPECT_CALL(kvsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
            .WillRepeatedly(::testing::Return(*(exp.rhCrc)));
    }
    if (exp.rhHash.has_value())
    {
        EXPECT_CALL(kvsConfigMock, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_HASH))
            .WillRepeatedly(::testing::Return(*(exp.rhHash)));
    }
}

namespace config
{

KeyValueStorage::KeyValueStorage(const KvsMappingT& mKvs, Result<void>& resOut) noexcept
{
    mockConfigKeyValueStoragePtr->_constructor(mKvs, resOut);
}

bool
KeyValueStorage::readable() const noexcept
{
    return mockConfigKeyValueStoragePtr->readable();
}

bool
KeyValueStorage::writable() const noexcept
{
    return mockConfigKeyValueStoragePtr->writable();
}

StorageUpdateStrategy
KeyValueStorage::updateStrategy() const noexcept
{
    return mockConfigKeyValueStoragePtr->updateStrategy();
}

RedundancyGranularity
KeyValueStorage::redundancy() const noexcept
{
    return mockConfigKeyValueStoragePtr->redundancy();
}

std::uint64_t
KeyValueStorage::maximumAllowedSize() const noexcept
{
    return mockConfigKeyValueStoragePtr->maximumAllowedSize();
}

std::uint32_t
KeyValueStorage::minimumSustainedSize() const noexcept
{
    return mockConfigKeyValueStoragePtr->minimumSustainedSize();
}

StringView
KeyValueStorage::name() const noexcept
{
    return mockConfigKeyValueStoragePtr->name();
}

const InstanceSpecifier&
KeyValueStorage::specifier() const noexcept
{
    return mockConfigKeyValueStoragePtr->specifier();
}

Span<const RedundancyHandling>
KeyValueStorage::redundancyHandlings() const noexcept
{
    return mockConfigKeyValueStoragePtr->redundancyHandlings();
}

Optional<RedundancyHandling>
KeyValueStorage::redundancyHandling(RedundancyHandling::Kind kind) const noexcept
{
    return mockConfigKeyValueStoragePtr->redundancyHandling(kind);
}

Span<const StringView>
KeyValueStorage::deploymentUris() const noexcept
{
    return mockConfigKeyValueStoragePtr->deploymentUris();
}

StringView
KeyValueStorage::version() const noexcept
{
    return mockConfigKeyValueStoragePtr->version();
}

Span<const DataElement>
KeyValueStorage::dataElements() const noexcept
{
    return mockConfigKeyValueStoragePtr->dataElements();
}

Optional<DataElement>
KeyValueStorage::dataElement(StringView keyName) const noexcept
{
    return mockConfigKeyValueStoragePtr->dataElement(keyName);
}

/// @note In case FS mock defines this too.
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

#endif  // MOCK_CONFIG_KEY_VALUE_STORAGE
