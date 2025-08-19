/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_CONFIG_H
#define MOCK_CONFIG_CONFIG_H

#include "config/config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;

class MockConfigConfig
{
public:
    MOCK_METHOD(StringView, centralStorageUri, (), (const, noexcept));

    MOCK_METHOD(Span<const config::FileStorage>, fileStorages, (), (const, noexcept));
    MOCK_METHOD(Optional<config::FileStorage>, fileStorage, (StringView), (const, noexcept));
    MOCK_METHOD(Optional<config::FileStorage>, fileStorage, (const InstanceSpecifier&), (const, noexcept));

    MOCK_METHOD(Span<const config::KeyValueStorage>, keyValueStorages, (), (const, noexcept));
    MOCK_METHOD(Optional<config::KeyValueStorage>, keyValueStorage, (StringView), (const, noexcept));
    MOCK_METHOD(Optional<config::KeyValueStorage>, keyValueStorage, (const InstanceSpecifier&), (const, noexcept));

    MOCK_METHOD(Result<config::Config>, getConfig, (), (noexcept));
};

std::unique_ptr<MockConfigConfig> mockConfigConfigPtr;

namespace config
{

// no need to mock, function is effectively a no-op
Config::Config() noexcept
{ }

StringView
Config::centralStorageUri() const noexcept
{
    return mockConfigConfigPtr->centralStorageUri();
}

Span<const FileStorage>
Config::fileStorages() const noexcept
{
    return mockConfigConfigPtr->fileStorages();
}

Optional<FileStorage>
Config::fileStorage(StringView portName) const noexcept
{
    return mockConfigConfigPtr->fileStorage(portName);
}

Optional<FileStorage>
Config::fileStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    return mockConfigConfigPtr->fileStorage(instanceSpecifier);
}

Span<const KeyValueStorage>
Config::keyValueStorages() const noexcept
{
    return mockConfigConfigPtr->keyValueStorages();
}

Optional<KeyValueStorage>
Config::keyValueStorage(StringView portName) const noexcept
{
    return mockConfigConfigPtr->keyValueStorage(portName);
}

Optional<KeyValueStorage>
Config::keyValueStorage(const InstanceSpecifier& instanceSpecifier) const noexcept
{
    return mockConfigConfigPtr->keyValueStorage(instanceSpecifier);
}

Result<Config>
getConfig() noexcept
{
    return mockConfigConfigPtr->getConfig();
}

}  // namespace config

#endif  // MOCK_CONFIG_CONFIG_H
