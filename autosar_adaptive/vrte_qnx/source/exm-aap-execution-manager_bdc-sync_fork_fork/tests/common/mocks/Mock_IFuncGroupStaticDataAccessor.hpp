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
/// @file      Mock_IFuncGroupStaticDataAccessor.hpp
/// @brief     Mock for the Interface: FGC <-> MFE FuncGroupStaticDataAccessor
/// @author    Denis Gurita
//====================================================================================

#ifndef _IMOCKFUNCGROUPSTATICDATAACCESSOR_HPP_INCLUDED
#define _IMOCKFUNCGROUPSTATICDATAACCESSOR_HPP_INCLUDED

#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{
class Mock_IFuncGroupStaticDataAccessor : public fga::IFuncGroupStaticDataAccessor
{
public:
    /*! Retrieve the list of application instance ids of a function group state mock
     *
     * \param[in]   id                  Function Group ID
     * \param[in]   funcGroupStateId    Function Group State ID
     * \param[out]  appInstIdList       Pointer to store the retrieved application instance id list
     * \param[out]   appInstIdListSize   Size of appInstIdList
     * \param[in]  appInstIdMaxListSize  Number of max App instance Ids
     *
     * \param[in]   funcGroupIdListSize Size of funcGroupIdList
     *
     * \return  StdReturnType
     * \retval  OK              OK
     * \retval  GENERAL_ERROR   Error occurred
     */
    MOCK_METHOD5(
            GetListOfAppInstanceIDs,
            StdReturnType(
                    const FuncGroupId& id,
                    const FuncGroupStateId& funcGroupStateId,
                    AppInstId* const appInstIdList,
                    uint32_t* noOfAppInstIds,
                    uint32_t appInstIdListSize));

    /// @brief Retrieve the list of all application instance ids of a function group
    /// @param[in]   funcGroupId         Function Group ID
    /// @param[out]  appInstIdList       Pointer to store the retrieved application instance id list
    /// @param[out]  appInstIdListSize   Size of appInstIdList
    /// @param[in]   appInstIdListMaxSize Number of app instances in appInstIdList
    /// @return  StdReturnType
    /// @retval  OK                       OK
    /// @retval  INVALID_ARGUMENTS        FuctionGroupId index is out of list range
    /// @retval  INSUFFICIENT_RESOURCES   Error occurred
    MOCK_METHOD4(
            GetListOfAllAppInstanceIDs,
            StdReturnType(
                    const FuncGroupId& funcGroupId,
                    AppInstId* const appInstIdList,
                    uint32_t* appInstIdListSize,
                    uint32_t appInstIdListMaxSize));

    /// @brief Retrieve the list of function group ids which reference the provided application instance id
    /// @param[in]   id                  Application Instance Id
    /// @param[out]  funcGroupIds        Reference to vector of function group ids
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    MOCK_METHOD2(GetListOfFuncGroupIdsByAppId, StdReturnType(const AppInstId& id, FuncGroupIds& funcGroupIds));

    MOCK_METHOD2(SetAppCurrentState, StdReturnType(const AppInstId appId, FuncGroupStateId fgstate));
    MOCK_METHOD3(
            GetFuncGroupState,
            StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupStateName));
    MOCK_METHOD2(
            GetAppCurrentStartupConfigurationName,
            StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD3(
            GetStartupConfigurationNameFromState,
            StdReturnType(
                    const AppInstId appId,
                    const FuncGroupStateId stateId,
                    cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD2(
            SetAppCurrentStartupConfigurationNameFromStateId,
            StdReturnType(const AppInstId appId, const FuncGroupStateId stateId));

    MOCK_METHOD2(GetNumberOfRestartAttempts, StdReturnType(const AppInstId appId, uint32_t& numberOfRestartAttempts));

    MOCK_METHOD1(IsAssignedMoreThanOneFg, bool(const AppInstId appId));
};
} // namespace testing
} // namespace exm

#endif
