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

///  @file      IFuncGroupStaticDataAccessor.hpp
///  @brief     Interface Definition: FGC <-> MFE FuncGroupStaticDataAccessor
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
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

    virtual ~IFuncGroupStaticDataAccessor() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    // rule of five
    IFuncGroupStaticDataAccessor() = default;
    IFuncGroupStaticDataAccessor(const IFuncGroupStaticDataAccessor&) = delete;
    IFuncGroupStaticDataAccessor(IFuncGroupStaticDataAccessor&&) = delete;
    IFuncGroupStaticDataAccessor& operator=(const IFuncGroupStaticDataAccessor&) = delete;
    IFuncGroupStaticDataAccessor& operator=(IFuncGroupStaticDataAccessor&&) = delete;

    /// @brief Retrieve the list of application instance ids of a function group state
    /// @param[in]   funcGroupId         Function Group ID
    /// @param[in]   funcGroupStateId    Function Group State ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    virtual StdReturnType GetListOfAppInstanceIDs(
            const FuncGroupId& funcGroupId,
            const FuncGroupStateId& funcGroupStateId,
            AppInstId* const appInstIdList,
            uint32_t* appInstIdListSize,
            uint32_t appInstIdListMaxSize) = 0;

    /// @brief Retrieve the list of all application instance ids of a function group
    /// @param[in]   funcGroupId         Function Group ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    /// @return  StdReturnType
    /// @retval  OK                       OK
    /// @retval  INVALID_ARGUMENTS        FuctionGroupId index is out of list range
    /// @retval  INSUFFICIENT_RESOURCES   Error occurred
    virtual StdReturnType GetListOfAllAppInstanceIDs(
            const FuncGroupId& funcGroupId,
            AppInstId* const appInstIdList,
            uint32_t* appInstIdListSize,
            uint32_t appInstIdListMaxSize) = 0;

    /// @brief Retrieve the list of function group ids which reference the provided application instance id
    /// @param[in]   id                  Application Instance Id
    /// @param[out]  funcGroupIds        Reference to vector of function group ids
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    virtual StdReturnType GetListOfFuncGroupIdsByAppId(const AppInstId& id, FuncGroupIds& funcGroupIds) = 0;

    /// @brief Retrive the Function Group state name.
    /// @param[in]   funcGroupId         ID of the Function Group
    /// @param[in]   funcGroupStateId    ID of the Function Group State
    /// @param[out]  funcGroupState      Reference to a buffer to store the Function Group State
    /// @return StdReturnType
    virtual StdReturnType
    GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState) = 0;

    /// @brief Setting the current function group state for an aplication
    /// @param[in]   appId         ID of the application
    /// @param[in]   fgstate       ID of the Function Group State
    /// @return StdReturnType
    virtual StdReturnType SetAppCurrentState(const AppInstId appId, FuncGroupStateId fgstate) = 0;

    /// @brief Retrieve the current startup configuration name that an application is using
    /// @param[in]    appId                 ID of the application
    /// @param[out]   configurationName     Configuration name
    /// @return StdReturnType
    virtual StdReturnType
    GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName) = 0;

    /// @brief Retrieve the current startup configuration name that an application is using from the state id
    /// @param[in]    appId                 ID of the application
    /// @param[in]    stateId               ID of the Function Group State
    /// @param[out]   configurationName     Configuration name
    /// @return StdReturnType
    virtual StdReturnType GetStartupConfigurationNameFromState(
            const AppInstId appId, const FuncGroupStateId stateId, cfgldr::IConfigLoaderDriver::ShortName& configurationName) = 0;

    /// @brief Setting the current startup configuration of an application from the state id
    /// @param[in]    appId                 ID of the application
    /// @param[in]    stateId               ID of the Function Group State
    /// @return StdReturnType
    virtual StdReturnType SetAppCurrentStartupConfigurationNameFromStateId(const AppInstId appId, const FuncGroupStateId stateId) = 0;

    /// @brief Retrieve the number of restart attempts an instance has
    /// @param[in]    appId                     ID of the application
    /// @param[out]   numberOfRestartAttempts   The number of restart attempts
    /// @return StdReturnType
    virtual StdReturnType GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts) = 0;
};
} // namespace fga
} // namespace exm
#endif
