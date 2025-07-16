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

#ifndef ARA_COM_UT_STUBS_ERROR_CODE_H
#define ARA_COM_UT_STUBS_ERROR_CODE_H

#define ThrowOrTerminate ThrowOrTerminateDelete
#include "ara/core/error_code.h"
#undef ThrowOrTerminate

namespace ara
{
namespace core
{
template<typename ExceptionType>
[[noreturn]] void ThrowOrTerminate(ErrorCode errorCode)
{
    if (errorCode.Value() != 0)
    {
        throw ExceptionType(std::move(errorCode));
    }
}

} // namespace core
} // namespace ara

#endif // ARA_COM_UT_STUBS_ERROR_CODE_H
