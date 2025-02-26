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
//
/// @file   Mock_ILogStaticDataAccessor.hpp
/// @brief  Mocking ILogStaticDataAccessor class
//====================================================================================

#ifndef _MOCK_ILOGSTATICDATAACCESSOR_HPP_
#define _MOCK_ILOGSTATICDATAACCESSOR_HPP_

#include <stdint.h>

#include "log/ILogStaticDataAccessor.hpp"
#include "gmock/gmock.h"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"

namespace exm
{
namespace testing
{

class Mock_ILogStaticDataAccessor : public log::ILogStaticDataAccessor
{
public:
    MOCK_METHOD2(GetProcessName, StdReturnType(AppInstId appId, char** processName));
};

} // namespace testing
} // namespace exm

#endif
