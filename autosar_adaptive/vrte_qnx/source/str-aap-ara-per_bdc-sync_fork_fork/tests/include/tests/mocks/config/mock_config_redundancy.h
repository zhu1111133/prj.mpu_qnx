/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CONFIG_REDUNDANCY_H
#define MOCK_CONFIG_REDUNDANCY_H

#include "config/redundancy.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Result;

using RhT = STRFlatBuffer::PersistencyRedundancyHandling;

class MockConfigRedundancyHandling
{
public:
    MOCK_METHOD(void, _constructor, (const RhT&, ara::core::StringView, Result<void>&), (noexcept));
    MOCK_METHOD(config::RedundancyHandling::Kind, kind, (), (const, noexcept));
    MOCK_METHOD(config::RedundancyHandling::Scope, scope, (), (const, noexcept));

    MOCK_METHOD(Optional<config::RedundancyHandlingMOutOfN>, asMOutOfN, (), (const, noexcept));
    MOCK_METHOD(Optional<config::RedundancyHandlingCrc>, asCrc, (), (const, noexcept));
    MOCK_METHOD(Optional<config::RedundancyHandlingHash>, asHash, (), (const, noexcept));
};

std::unique_ptr<MockConfigRedundancyHandling> mockConfigRedundancyHandlingPtr;

namespace config
{

RedundancyHandling::RedundancyHandling(const RhT& rh, ara::core::StringView storageName, Result<void>& resOut) noexcept
{
    mockConfigRedundancyHandlingPtr->_constructor(rh, storageName, resOut);
}

RedundancyHandling::Kind
RedundancyHandling::kind() const noexcept
{
    return mockConfigRedundancyHandlingPtr->kind();
}

RedundancyHandling::Scope
RedundancyHandling::scope() const noexcept
{
    return mockConfigRedundancyHandlingPtr->scope();
}

Optional<RedundancyHandlingMOutOfN>
RedundancyHandling::asMOutOfN() const noexcept
{
    return mockConfigRedundancyHandlingPtr->asMOutOfN();
}

Optional<RedundancyHandlingCrc>
RedundancyHandling::asCrc() const noexcept
{
    return mockConfigRedundancyHandlingPtr->asCrc();
}

Optional<RedundancyHandlingHash>
RedundancyHandling::asHash() const noexcept
{
    return mockConfigRedundancyHandlingPtr->asHash();
}

}  // namespace config

class MockConfigRedundancyHandlingMOutOfN
{
public:
    MOCK_METHOD(std::uint8_t, mike, (), (const, noexcept));
    MOCK_METHOD(std::uint8_t, november, (), (const, noexcept));
};

std::unique_ptr<MockConfigRedundancyHandlingMOutOfN> mockConfigRedundancyHandlingMOutOfNPtr;

namespace config
{

std::uint8_t
RedundancyHandlingMOutOfN::mike() const noexcept
{
    return mockConfigRedundancyHandlingMOutOfNPtr->mike();
}

std::uint8_t
RedundancyHandlingMOutOfN::november() const noexcept
{
    return mockConfigRedundancyHandlingMOutOfNPtr->november();
}

std::uint8_t
RedundancyHandlingMOutOfN::m() const noexcept
{
    return this->mike();
}

std::uint8_t
RedundancyHandlingMOutOfN::n() const noexcept
{
    return this->november();
}

}  // namespace config

class MockConfigRedundancyHandlingChecksum
{
public:
    MOCK_METHOD(config::RedundancyHandlingChecksum::AlgorithmFamily, algorithmFamily, (), (const, noexcept));
    MOCK_METHOD(std::uint32_t, length, (), (const, noexcept));
};

std::unique_ptr<MockConfigRedundancyHandlingChecksum> mockConfigRedundancyHandlingChecksumPtr;

namespace config
{

RedundancyHandlingChecksum::AlgorithmFamily
RedundancyHandlingChecksum::algorithmFamily() const noexcept
{
    return mockConfigRedundancyHandlingChecksumPtr->algorithmFamily();
}

std::uint32_t
RedundancyHandlingChecksum::length() const noexcept
{
    return mockConfigRedundancyHandlingChecksumPtr->length();
}

}  // namespace config

class MockConfigRedundancyHandlingHash
{
public:
    MOCK_METHOD(std::uint32_t, initializationVectorLength, (), (const, noexcept));
};

std::unique_ptr<MockConfigRedundancyHandlingHash> mockConfigRedundancyHandlingHashPtr;

namespace config
{

std::uint32_t
RedundancyHandlingHash::initializationVectorLength() const noexcept
{
    return mockConfigRedundancyHandlingHashPtr->initializationVectorLength();
}

}  // namespace config

#endif  // MOCK_CONFIG_REDUNDANCY_H
