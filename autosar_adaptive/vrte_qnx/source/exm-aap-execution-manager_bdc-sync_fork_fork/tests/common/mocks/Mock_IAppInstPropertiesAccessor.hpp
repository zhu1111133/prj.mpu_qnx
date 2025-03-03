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
/// @file      Mock_IAppInstPropertiesAccessor.hpp
/// @brief     Mock for the Interface: MFE <-> APL AppInstanceLauncher
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_IAPPINSTPROPERTIESACCESSOR_HPP_INCLUDED
#define _MOCK_IAPPINSTPROPERTIESACCESSOR_HPP_INCLUDED

#include "apl/IAppInstPropertiesAccessor.hpp"
#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{
namespace testing
{

/*! \class    IAppInstPropertiesAccessor
 *  \brief    Mock class which defines the Interface between the APL and the MFE
 */
class Mock_IAppInstPropertiesAccessor : public apl::IAppInstPropertiesAccessor
{
public:
    /*! Get the Application Dependencies
     */
    MOCK_METHOD2(GetAppDependencies, StdReturnType(const AppInstId appId, DependenciesWithAppId& dependencies));

    /*! Get the Application Resolver
     */
    MOCK_METHOD2(GetAppResolvers, StdReturnType(const AppInstId appId, ResolversWithAppId& resolvers));

    /*! Get the Application Info
     */
    MOCK_METHOD2(GetAppInfo, StdReturnType(const AppInstId appId, utils::ApplicationInfo& appInfo));

    /*! Check Dependency Error
     */
    MOCK_METHOD3(CheckDependencyError, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application));

    /*! Get the Function group id
     */
    MOCK_METHOD2(GetProcessRegisteredFuncGroup, StdReturnType(AppInstId appId, FuncGroupId& funcGroupId));

    /*! Get the State id
     */
    MOCK_METHOD2(GetProcessState, StdReturnType(AppInstId appId, FuncGroupStateId& functionGroupStateId));

    MOCK_METHOD2(GetNumberOfRestartAttempts, StdReturnType(const AppInstId appId, uint32_t& numberOfRestartAttempts));

    MOCK_METHOD1(IsAssignedMoreThanOneFg, bool(AppInstId application));
};

} // namespace testing
} // namespace exm

#endif
