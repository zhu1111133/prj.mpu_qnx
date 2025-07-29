/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_VERSIONNUMBER_H
#define MOCK_VERSIONNUMBER_H

#include "update_and_install/IVersionNumber.h"

#include <gmock/gmock.h>

#include <memory>

class MockVersionNumber : public update_and_install::IVersionNumber
{
public:
    MockVersionNumber() noexcept {};
    MockVersionNumber(const ara::core::String&) noexcept {};
    virtual ~MockVersionNumber() noexcept {};

    bool
    isValid() const noexcept
    {
        return mock_isValid();
    };

    ara::core::String
    to_string() const noexcept
    {
        return mock_to_string();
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

    MOCK_CONST_METHOD1(mock_make_shared, void(const ara::core::String& version));
    MOCK_CONST_METHOD0(mock_isValid, bool());
    MOCK_CONST_METHOD0(mock_to_string, ara::core::String());

    MOCK_CONST_METHOD0(mock_isLowerThan, bool());
    MOCK_CONST_METHOD0(mock_isEqualTo, bool());
};

std::shared_ptr<MockVersionNumber> mockVersionNumberPtr;

namespace update_and_install
{
std::shared_ptr<IVersionNumber>
make_sharedVersionNumber(const ara::core::String& version)
{
    mockVersionNumberPtr->mock_make_shared(version);
    return mockVersionNumberPtr;
}
}  // namespace update_and_install

#endif  // MOCK_VERSIONNUMBER_H
