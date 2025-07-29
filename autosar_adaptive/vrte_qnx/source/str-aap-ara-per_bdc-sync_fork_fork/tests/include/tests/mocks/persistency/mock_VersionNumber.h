/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_VERSIONNUMBER_H
#define MOCK_VERSIONNUMBER_H

#include "persistency/IVersionNumber.h"
#include "ara/core/string_view.h"

#include <gmock/gmock.h>

#include <memory>

class MockVersionNumber : public persistency::IVersionNumber
{
public:
    MockVersionNumber() noexcept {};
    MockVersionNumber(const ara::core::StringView&) noexcept {};
    virtual ~MockVersionNumber() noexcept {};

    bool
    isValid() const noexcept
    {
        return mock_isValid();
    };

    bool
    isLowerThan(const IVersionNumber&) const noexcept
    {
        return mock_isLowerThan();
    }

    bool
    isEqualTo(const IVersionNumber&) const noexcept
    {
        return mock_isEqualTo();
    }

    MOCK_METHOD(void, mock_make_shared, (const ara::core::StringView& version), (const));
    MOCK_METHOD(bool, mock_isValid, (), (const));

    MOCK_METHOD(bool, mock_isLowerThan, (), (const));
    MOCK_METHOD(bool, mock_isEqualTo, (), (const));
};

std::shared_ptr<MockVersionNumber> mockVersionNumberPtr;

namespace persistency
{
std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::StringView& version)
{
    mockVersionNumberPtr->mock_make_shared(version);
    return mockVersionNumberPtr;
}
}  // namespace persistency

#endif  // MOCK_VERSIONNUMBER_H
