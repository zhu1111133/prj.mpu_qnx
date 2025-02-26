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
/// @file   Mock_IExecInstanceStaticDataAccessor.hpp
/// @brief  Mocking IExecInstanceStaticDataAccessor class
//====================================================================================

#ifndef _MOCK_IEXECINSTANCESTATICDATAACCESSOR_HPP_
#define _MOCK_IEXECINSTANCESTATICDATAACCESSOR_HPP_

#include <stdint.h>

#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "prd_base/ArgumentsAndEnvVarsList.hpp"
#include "gmock/gmock.h"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/ProcessStaticAttributes.hpp"

namespace exm
{
namespace testing
{

class Mock_IExecInstanceStaticDataAccessor : public prd::IExecInstanceStaticDataAccessor
{
public:
    MOCK_METHOD2(GetAppInfo, StdReturnType(AppInstId appId, utils::ApplicationInfo& appinfo));
    MOCK_METHOD2(GetExecutableName, StdReturnType(AppInstId appId, utils::exeString& executableName));
    MOCK_METHOD3(
            GetProcessStaticAttributes,
            StdReturnType(
                    AppInstId appId, utils::ProcessStaticAttributes& attr, prd::ListEnvVariablesAndArguments& listEnvAndArg));
};

} // namespace testing
} // namespace exm

#endif
