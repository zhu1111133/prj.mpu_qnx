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
 *  \brief     Interface Mock: FGC <-> MFE FuncGroupStaticDataAccessor
 *  \copyright Robert Bosch GmbH  2018
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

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
    MOCK_METHOD5(GetListOfAppInstanceIDs, StdReturnType(const FuncGroupId& id, const FuncGroupStateId& funcGroupStateId, AppInstId* const appInstIdList, uint32_t* noOfAppInstIds, uint32_t appInstIdListSize));

    /// @brief Retrieve the list of function group ids which reference the provided application instance id
    /// @param[in]   id                  Application Instance Id
    /// @param[out]  funcGroupIds        Reference to vector of function group ids
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    MOCK_METHOD2(GetListOfFuncGroupIdsByAppId, StdReturnType(const AppInstId& id, FuncGroupIds& funcGroupIds));

    MOCK_METHOD2(SetAppCurrentState, StdReturnType(const AppInstId appId, FuncGroupStateId fgstate));
    MOCK_METHOD3(GetFuncGroupState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupStateName));
    MOCK_METHOD2(GetAppCurrentStartupConfigurationName, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD3(GetStartupConfigurationNameFromState, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD2(SetAppCurrentStartupConfigurationNameFromStateName, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState));
    
    MOCK_METHOD2(GetNumberOfRestartAttempts, StdReturnType(const AppInstId appId, uint32_t& numberOfRestartAttempts));

};
}
}

#endif
