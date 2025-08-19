/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_PER_MOCK_CONFIG_VALIDATION_H
#define ARA_PER_MOCK_CONFIG_VALIDATION_H

#include "config/_detail/validation.h"

#include <gmock/gmock.h>

class MockConfigValidation
{
public:
    MOCK_METHOD(bool, isUriStringValid, (ara::core::StringView), (const, noexcept));
};

std::unique_ptr<MockConfigValidation> mockConfigValidationPtr;

namespace config
{
namespace _detail
{

bool
Validation::isUriStringValid(ara::core::StringView uriString) noexcept
{
    return mockConfigValidationPtr->isUriStringValid(uriString);
}

}  // namespace _detail
}  // namespace config

#endif  //ARA_PER_MOCK_CONFIG_VALIDATION_H
