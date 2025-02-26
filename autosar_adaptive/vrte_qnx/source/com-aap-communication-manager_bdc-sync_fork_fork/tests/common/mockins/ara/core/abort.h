//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_CORE_ABORT_H_
#define ARA_CORE_ABORT_H_

#include "mocks/ara/core/Mock_abort.h"

namespace ara
{
namespace core
{
inline namespace mockin
{
mock::Mock_Abort* Mock_Abort_ptr;
} // namespace mockin

[[noreturn]] void Abort(char const* text)
{
    mockin::Mock_Abort_ptr->Abort(text);
    throw std::runtime_error("");
}

} // namespace core
} // namespace ara

#endif // ARA_CORE_ABORT_H_
