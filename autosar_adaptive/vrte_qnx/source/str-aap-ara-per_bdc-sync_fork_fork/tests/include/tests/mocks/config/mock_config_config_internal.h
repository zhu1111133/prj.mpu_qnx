/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_CONFIG_INTERNAL_H
#define MOCK_CONFIG_CONFIG_INTERNAL_H

#include "mock_config_file_storage.h"
#include "mock_config_key_value_storage.h"

#include "config/_detail/config_internal.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Map;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;

class MockConfigConfigInternal
{
public:
    MOCK_METHOD(StringView, centralStorageUri, (), (const, noexcept));
    MOCK_METHOD(Span<const config::FileStorage>, fsList, (), (const, noexcept));
    MOCK_METHOD(Span<const config::KeyValueStorage>, kvsList, (), (const, noexcept));
    MOCK_METHOD((const Map<StringView, std::size_t>&), fsIndexMap, (), (const, noexcept));
    MOCK_METHOD((const Map<StringView, std::size_t>&), kvsIndexMap, (), (const, noexcept));
};

std::unique_ptr<MockConfigConfigInternal> mockConfigConfigInternalPtr;

namespace config
{
namespace _detail
{

ConfigInternal::ConfigInternal(Result<void>& resOut) noexcept
{
    // don't call a mocked function here, makes unit testing a nightmare
    // because this function is only called once (initializes static function local)
    static_cast<void>(resOut);
}

StringView
ConfigInternal::centralStorageUri() const noexcept
{
    return mockConfigConfigInternalPtr->centralStorageUri();
}

Span<const config::FileStorage>
ConfigInternal::fsList() const noexcept
{
    return mockConfigConfigInternalPtr->fsList();
}

Span<const config::KeyValueStorage>
ConfigInternal::kvsList() const noexcept
{
    return mockConfigConfigInternalPtr->kvsList();
}

const Map<StringView, std::size_t>&
ConfigInternal::fsIndexMap() const noexcept
{
    return mockConfigConfigInternalPtr->fsIndexMap();
}

const Map<StringView, std::size_t>&
ConfigInternal::kvsIndexMap() const noexcept
{
    return mockConfigConfigInternalPtr->kvsIndexMap();
}

}  // namespace _detail
}  // namespace config

#endif  // MOCK_CONFIG_CONFIG_INTERNAL_H
