//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_COM_UT_STUBS_ABORT_H
#define ARA_COM_UT_STUBS_ABORT_H

#define Abort AbortDelete
#include "ara/core/abort.h"
#undef Abort
namespace ara
{
namespace core
{
[[noreturn]] static inline void Abort(char const* text) noexcept
{
    if (std::string(text) != "No Error.")
    {
        std::abort();
    }
}

} // namespace core
} // namespace ara

#endif // ARA_COM_UT_STUBS_ABORT_H
