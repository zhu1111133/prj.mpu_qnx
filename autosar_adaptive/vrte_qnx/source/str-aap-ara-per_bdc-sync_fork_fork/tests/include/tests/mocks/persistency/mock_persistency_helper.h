/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_HELPER_H
#define MOCK_PERSISTENCY_HELPER_H

#include "utils/persistency_helper.h"

#include <gmock/gmock.h>

/// @brief Class that contains the mocked version of persistency helper types
class MockPersistencyHelper
{
public:
    /// @brief Mocked version of AbortIfPersistencyNotInitialized
    MOCK_METHOD(void, AbortIfPersistencyNotInitialized, ());
};

MockPersistencyHelper* mockPersistencyHelper = nullptr;

namespace utils
{
void
AbortIfPersistencyNotInitialized()
{
    mockPersistencyHelper->AbortIfPersistencyNotInitialized();
}
}  // namespace utils

#endif  // MOCK_PERSISTENCY_HELPER_H
