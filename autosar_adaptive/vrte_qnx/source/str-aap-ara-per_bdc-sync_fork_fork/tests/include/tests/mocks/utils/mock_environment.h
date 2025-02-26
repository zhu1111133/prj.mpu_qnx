/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_ENVIRONMENT_H
#define MOCK_ENVIRONMENT_H

#include "utils/environment.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

#include <memory>

using ara::core::Optional;
using ara::core::Span;
using ara::core::StringView;

class MockEnvironment
{
public:
    MOCK_METHOD(Optional<StringView>, get, (const utils::pmr::String&, Span<char>), (noexcept));
    MOCK_METHOD(StringView, processIdentifier, (), (noexcept));
    MOCK_METHOD(StringView, executableVersion, (), (noexcept));
};

std::unique_ptr<MockEnvironment> mockEnvironmentPtr;

namespace utils
{

Optional<StringView>
Environment::get(const utils::pmr::String& key, Span<char> outBuf) noexcept
{
    return mockEnvironmentPtr->get(key, outBuf);
}

StringView
Environment::processIdentifier() noexcept
{
    return mockEnvironmentPtr->processIdentifier();
}

StringView
Environment::executableVersion() noexcept
{
    return mockEnvironmentPtr->executableVersion();
}

}  // namespace utils

#endif  // MOCK_ENVIRONMENT_H
