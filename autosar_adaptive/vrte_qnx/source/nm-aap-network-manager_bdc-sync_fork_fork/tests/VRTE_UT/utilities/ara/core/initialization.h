//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef ARA_CORE_INITIALIZATION_H_
#define ARA_CORE_INITIALIZATION_H_

#include "gmock/gmock.h"
#include "ara/core/result.h"

namespace ara
{
namespace core
{

struct _Initialize
{
    ara::core::Result<void> operator()()
    {
        return apply_internal();
    }

    MOCK_METHOD0(apply_internal, ara::core::Result<void>(void));
} Initialize;

struct _Deinitialize
{
    ara::core::Result<void> operator()()
    {
        return apply_internal();
    }

    MOCK_METHOD0(apply_internal, ara::core::Result<void>(void));
} Deinitialize;

} // namespace core
} // namespace ara

#endif // ARA_CORE_INITIALIZATION_H_