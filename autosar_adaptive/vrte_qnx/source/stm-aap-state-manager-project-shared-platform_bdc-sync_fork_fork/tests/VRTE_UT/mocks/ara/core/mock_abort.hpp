//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file abort.h
/// @brief Interface to ara::core::Abort
//==============================================================================

#ifndef MOCK_ARA_CORE_ABORT_HPP_
#define MOCK_ARA_CORE_ABORT_HPP_

#include "bosch/vrte/stm/mock_base.hpp"

using AbortHandler = void (*)();

namespace ara
{
namespace core
{

class MockAbort
{
public:
    MOCK_METHOD1(SetAbortHandler, AbortHandler(AbortHandler));
    MOCK_METHOD1(Abort, void(char const*));
};

MockAbort* mockAbortPtr;

AbortHandler SetAbortHandler(AbortHandler handler) noexcept
{
    return mockAbortPtr->SetAbortHandler(handler);
}

[[noreturn]] void Abort(char const* text) noexcept
{
    mockAbortPtr->Abort(text);
    std::abort();
}

CREATE_MOCK_INSTANCE(MockAbort, mockAbortPtr);

}  // namespace core
}  // namespace ara

#endif  // MOCK_ARA_CORE_ABORT_HPP_
