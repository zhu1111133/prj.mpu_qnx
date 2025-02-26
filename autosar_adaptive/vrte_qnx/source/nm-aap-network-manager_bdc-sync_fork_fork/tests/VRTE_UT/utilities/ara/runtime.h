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
#ifndef ARA_COM_RUNTIME_RUNTIME_H
#define ARA_COM_RUNTIME_RUNTIME_H

#include "gmock/gmock.h"
#include <string.h>

namespace ara
{
namespace Runtime
{

class Runtime
{
};

struct _GetInstance
{
    Runtime& operator()(const std::string&)
    {
        return apply_internal();
    }

    MOCK_METHOD0(apply_internal, Runtime&(void));
} GetInstance;

} // namespace Runtime
} // namespace ara

#endif // ARA_COM_RUNTIME_RUNTIME_H