//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      IFuncGroupStaticDataAccessor.hpp
///  @brief     Interface Definition: FGC <-> MFE FuncGroupStaticDataAccessor
///  @copyright Robert Bosch GmbH  2018
///  @author

#ifndef _IFUNCGROUPSTATICDATAACCESSOR_HPP_INCLUDED
#define _IFUNCGROUPSTATICDATAACCESSOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/vector.hpp"
#include "fga/FuncGroupName.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"

#include <stdint.h>

namespace exm
{
namespace fga
{

///  @class    IFuncGroupStaticDataAccessor
///  @brief    Abstract class which defines the Interface between the FGM and the MFE
class IFuncGroupStaticDataAccessor
{
public:
    /// @brief Destructor

    virtual ~IFuncGroupStaticDataAccessor() {}; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFuncGroupStaticDataAccessor() = default;
    IFuncGroupStaticDataAccessor(const IFuncGroupStaticDataAccessor&) = delete;
    IFuncGroupStaticDataAccessor(IFuncGroupStaticDataAccessor&&) = delete;
    IFuncGroupStaticDataAccessor& operator=(const IFuncGroupStaticDataAccessor&) = delete;
    IFuncGroupStaticDataAccessor& operator=(IFuncGroupStaticDataAccessor&&) = delete;

    /// @brief Retrieve the list of application instance ids of a function group state
    /// @param[in]   id                  Function Group ID
    /// @param[in]   funcGroupStateId    Function Group State ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType GetListOfAppInstanceIDs(
        const FuncGroupId& id,
        const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize,
        uint32_t appInstIdListMaxSize)
        = 0;

    /// @brief Retrieve the list of function group ids which reference the provided application instance id
    /// @param[in]   id                  Application Instance Id
    /// @param[out]  funcGroupIds        Reference to vector of function group ids
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetListOfFuncGroupIdsByAppId(
        const AppInstId& id,
        FuncGroupIds& funcGroupIds)
        = 0;

    /// @brief Retrive the Function Group state name.
    /// @param[in]   funcGroupId         ID of the Function Group
    /// @param[in]   funcGroupStateId    ID of the Function Group State
    /// @param[out]  funcGroupState      Reference to a buffer to store the Function Group State
    /// @return StdReturnType
    virtual StdReturnType GetFuncGroupState(
        FuncGroupId funcGroupId,
        FuncGroupStateId funcGroupStateId,
        fga::FuncGroupStateName& funcGroupStateName) = 0;

    /// @brief Setting the current function group state for an aplication
    /// @param[in]   appId         ID of the application
    /// @param[in]   fgstate       ID of the Function Group State
    /// @return StdReturnType
    virtual StdReturnType SetAppCurrentState(const AppInstId appId, FuncGroupStateId fgstate) = 0;

    /// @brief Retrieve the current startup configuration name that an application is using
    /// @param[in]    appId                 ID of the application
    /// @param[out]   configurationName     Configuration name
    /// @return StdReturnType
    virtual StdReturnType GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName) = 0;

    /// @brief Retrieve the current startup configuration name that an application is using from the state name
    /// @param[in]    appId                 ID of the application
    /// @param[in]    fgState               Name of the Function Group State
    /// @param[out]   configurationName     Configuration name
    /// @return StdReturnType
    virtual StdReturnType GetStartupConfigurationNameFromState(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState, cfgldr::IConfigLoaderDriver::ShortName& configurationName) = 0;

    /// @brief Setting the current startup configuration of an application from the state name
    /// @param[in]    appId                 ID of the application
    /// @param[in]    fgState               Name of the Function Group State
    /// @return StdReturnType
    virtual StdReturnType SetAppCurrentStartupConfigurationNameFromStateName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState) = 0;

    /// @brief Retrieve the number of restart attempts an instance has
    /// @param[in]    appId                     ID of the application
    /// @param[out]   numberOfRestartAttempts   The number of restart attempts
    /// @return StdReturnType
    virtual StdReturnType GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts) = 0;
};
}
}
#endif
