/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/core/abort.h>

#include <gmock/gmock.h>

using ara::core::Abort;

/// @brief Class that contains the mocked version of ara::core global types
class MockAraCoreGlobalFunction
{
public:
    /// @brief Mocked version of Abort
    MOCK_METHOD(void, Abort, (const char*), (noexcept));
};

MockAraCoreGlobalFunction* mockAraCoreGlobalFunction = nullptr;

namespace ara
{
namespace core
{
void
Abort(const char* text) noexcept
{
    mockAraCoreGlobalFunction->Abort(text);
    std::abort();
}
}  // namespace core
}  // namespace ara
