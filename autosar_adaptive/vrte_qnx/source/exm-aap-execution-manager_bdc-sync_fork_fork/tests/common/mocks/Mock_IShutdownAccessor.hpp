//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#ifndef _MOCK_IShutdownAccessor_HPP_INCLUDED
#define _MOCK_IShutdownAccessor_HPP_INCLUDED

#include "gmock/gmock.h"

#include "fga/IShutdownAccessor.hpp"

#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_IShutdownAccessor : public fga::IShutdownAccessor
{
public:
    MOCK_METHOD3(
            GetListOfFuncGroupIds,
            StdReturnType(FuncGroupId* const funcGroupIdList, uint32_t* funcGroupIdListSize, const uint32_t funcGroupIdListMaxSize));
};

} // namespace testing
} // namespace exm

#endif
