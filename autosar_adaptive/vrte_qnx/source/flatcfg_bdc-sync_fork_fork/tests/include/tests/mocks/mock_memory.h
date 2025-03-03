/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include "flatcfg/make_shared.h"

using ara::core::Abort;

/// @brief Class that contains the mocked version of memory
class MockMakeShared
{
public:
    /// @brief Mocked version of Abort
    MOCK_METHOD2(makeSharedNothrow, std::shared_ptr<char>(char*, void (*d)(void*)));
};

MockMakeShared* mockMakeShared = nullptr;

namespace memory
{
std::shared_ptr<char> makeSharedNothrow(char* ptr, void (*d)(void*)) noexcept
{
    return mockMakeShared->makeSharedNothrow(ptr, d);
}
} // namespace memory
