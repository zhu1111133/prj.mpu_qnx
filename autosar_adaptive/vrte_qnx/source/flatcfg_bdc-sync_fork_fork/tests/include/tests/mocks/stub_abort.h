/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef STUB_ABORT_H
#define STUB_ABORT_H

#include <cstddef>
#include <cstdio>
#include <cstdlib>

static const int STUB_ARA_CORE_ABORT_EXIT_CODE = 42;

namespace ara
{
namespace core
{

/// @brief Custom implementation of abort so that we don't need to link to libcore-types.so
/// @details This function cannot return, since that would change the control flow where it gets called, possibly
///          resulting in UB (undefined behaviour). The behaviour is kept as close as possible to the real function.
///          Mocking is precarious in death tests (which is required to test this), so no mocking is done.
[[noreturn]] void Abort(const char* message) noexcept
{
    std::fprintf(stderr, "%s", message);
    std::fflush(stderr);
    std::exit(STUB_ARA_CORE_ABORT_EXIT_CODE);
}

} // namespace core
} // namespace ara

#endif // STUB_ABORT_H
