//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      AppInstanceController.hpp
///  @brief     App Instance Controller Header
///  @copyright Robert Bosch GmbH  2018
///  @author    Christopher Schwager


#ifndef _APPINSTANCECONTROLLER_HPP_INCLUDED
#define _APPINSTANCECONTROLLER_HPP_INCLUDED

#include "apw/IAppInstanceWorker.hpp"
#include "apw/IAppInstanceWorkerNotificator.hpp"
#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "rep/ICriticalError.hpp"

#include "fgm/FuncGroupManagerConfig.hpp"
#include "utils/Mutex.hpp"
#include "utils/MutexGuard.hpp"

namespace exm
{
namespace fgm
{
class FuncGroupContainer;

///  @class    AppInstanceController
///  @brief    Controls the request to start and stop applications to SCL

class AppInstanceController : public IAppInstanceWorkerNotificator
{
public:
    /// @brief Default Constructor is deleted

    AppInstanceController() = delete;

    /// @brief Constructor
    /// @param[in]   appInstanceLnchr        Reference to the AppInstanceLauncher instance
    /// @param[in]   staticDataAccssr        Reference to the FuncGroupStaticDataAccessor instance
    /// @param[in]   funcGroupCntnr          Reference to the FuncGroupContainer
    /// @param[in]   setErrorReporter        Reference to the ICriticalError error reporter instance.

    AppInstanceController(
            IAppInstanceWorker &appInstanceLnchr,
            fga::IFuncGroupStaticDataAccessor &staticDataAccssr,
            FuncGroupContainer &funcGroupCntnr,
            rep::ICriticalError &setErrorReporter);

    /// @brief Destructor
    ~AppInstanceController() override;

    /// @brief No copy constructor needed.
    AppInstanceController(const AppInstanceController&) = delete;

    /// @brief No copy assignment operator needed.
    AppInstanceController& operator=(const AppInstanceController&) = delete;

    // rule of five
    AppInstanceController(AppInstanceController&&) = delete;
    AppInstanceController& operator=(AppInstanceController&&) = delete;

    /// @brief Start an Application Instance
    /// @param[in]   appInstId       Id of the Application Instance to be started
    /// @param[out]  alreadyStarted  Indicates if the Application Instance is already started
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType StartAppInst(
            const AppInstId &appInstId,
            bool * const alreadyStarted);

    /// @brief Stop an Application Instance
    /// @param[in]   appInstId       Id of the Application Instance to be stopped
    /// @param[out]  alreadyStopped  Indicates if stopping the Application Instance is already in progress
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType StopAppInst(
            const AppInstId &appInstId,
            bool * const alreadyStopped);

    /// @brief Realization of the callback of the IAppInstanceWorkerNotificator interface
    /// @param[in]   appInstId       Id of the Application Instance
    /// @param[in]   appInstStatus   New Application Instance status
    /// @param[in]   termState       Terminate status of the application
    /// @return  void
    void AppInstStatusChanged(
        const AppInstId& appInstId,
        const AppInstStatus& appInstStatus,
        const apl::IProcess::AppTermState termState) override;

private:
    /// @brief Struct representing a counter associated with an AppInstId
    struct AppInstanceCounter
    {
        AppInstId appInstId; //!< Id of the Application Instance
        uint32_t noOfFuncGroupRequesters; //!< Number of funcGroups which requests the appInstId to be running
        bool appInstIdIsRunning;  //!< Flag showing that Application Instance is running or not
        uint32_t numberOfRestarts;
    };

    /// @brief Creates a reference counter for an AppInstId
    /// @param[in]   appInstId       Id of the Application Instance to be started or stopped
    /// @param[out]  index           index in the appInstanceCounters array
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred

    StdReturnType CreateAppInstCounter(
        const AppInstId &appInstId,
        uint32_t * const index);

    /// @brief Gets or creates a reference counter for an AppInstId
    /// @param[in]   appInstId       Id of the Application Instance to be started or stopped
    /// @param[out]  index           index in the appInstanceCounters array
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  GENERAL_ERROR   Error occurred
    StdReturnType GetOrCreateIndexOfAppInstCounter(
            const AppInstId &appInstId,
            uint32_t * const index);

    /// @brief   Reference to the AppInstanceLauncher
    IAppInstanceWorker &appInstanceLauncher;
    /// @brief   Interface FGM <-> MFE for accessing static function group data
    fga::IFuncGroupStaticDataAccessor &staticDataAccessor;
    /// @brief   Reference to the FuncGroupContainer
    FuncGroupContainer &funcGroupContainer;
    /// @brief   Array of AppInstanceCounter instances which are used to manage the start and stop requests
    AppInstanceCounter appInstanceCounters[config::noOfSupportedApplicationInstances];
    /// @brief   Next free element in the appInstanceCounters array
    uint32_t nextFreeAppInstanceCounter;
    /// @brief   Mutex to limit the access to the appInstanceCounters array
    utils::Mutex counterGuard;
    /// @brief   Reference to error reporter for critical errors.
    rep::ICriticalError &errorReporter;
};

} // namespace fgm
} // namespace exm

#endif
