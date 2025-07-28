//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     Interface Mock: MFE <-> APL AppInstanceLauncher
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
    MOCK_METHOD2(GetProcessRegisteredFuncGroup, StdReturnType( AppInstId appId, FuncGroupId& funcGroupId));

    /*! Get the State id
         */
    MOCK_METHOD2(GetProcessState, StdReturnType(AppInstId appId, FuncGroupStateId& functionGroupStateId));

    MOCK_METHOD2(GetNumberOfRestartAttempts, StdReturnType(const AppInstId appId, uint32_t& numberOfRestartAttempts));
};

}
}

#endif
