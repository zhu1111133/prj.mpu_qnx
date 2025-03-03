//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      StartupStateStarter.hpp
/// @brief     Declaration/Definition of StartupStateStarter
/// @author    baetz
//=============================================================================
#ifndef STARTUPSTATESTARTER_HPP_
#define STARTUPSTATESTARTER_HPP_

#include "fgm/IFuncGroupNotificator.hpp"
#include "fgm/IFuncGroup.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/Timeout.hpp"
#include "utils/Expectations.hpp"
#include "rep/ICriticalError.hpp"
namespace exm
{

namespace em
{

// Forward declaration of ExecutionManagerBase
class ExecutionManagerBase;

/// @brief Simple helper class to bring the system in MachineState.Startup on startup.
class StartupStateStarter : public IFuncGroupNotificator, public utils::ITimeoutNotificator
{
public:
    /// @brief: Constructor
    /// @param rep      interface to the Error reporter
    StartupStateStarter(utils::Expectations& waitForStartup, rep::ICriticalError& rep);
    /// @brief: Empty destructor
    ~StartupStateStarter() override;

    /// @brief prevent copy construction
    StartupStateStarter(const StartupStateStarter& other) = delete;

    /// @brief prevent copy assignment
    StartupStateStarter& operator=(const StartupStateStarter& other) = delete;
    
    // rule of five
    StartupStateStarter( StartupStateStarter&&) = delete;
    StartupStateStarter& operator=( StartupStateStarter&&) = delete;

    /// @brief Start the transition to MachineState.Startup.
    ///
    /// @traceid{SWS_EM_02250}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// Non-blocking call. Returns once the request was dispatched to FGM.
    /// If request fails after dispatch, the callback notifications will
    /// invoke the ExecutionManager::cancel method asynchronously.
    /// @param[in] timeServer   Reference to a timeout server object to observe the timeout.
    /// @param[in] translator   Reference to the MFE to get the IDs of MachineState and Startup
    /// @param[in] fgm          Reference to FuncGroupManager to actually start the transition.
    /// @param[in] timeoutMs    Timeout value for the entire state transition. Don't choose too
    /// small.
    /// @return OK if request was successfully dispatched, else some error code.
    StdReturnType StartTransition(
        utils::ITimeoutServer& timeServer,
        fga::IFuncGroupUniqueIdTranslator& translator,
        IFuncGroup& fgm,
        uint32_t timeoutMs);

    /// @brief Callback invoked by FGM when transition was done.
    ///
    /// If group is MachineState and state is Startup, nothing will happen
    /// except for timeout cancellation.
    /// If not, this indicates an error and caller->cancel() is called (if not nullptr).
    /// @param[in] group    Function Group that changed state.
    /// @param[in] state    New state of the Function Group.
    void FuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state) override;

    /// @brief Callback invoked by FGM when transition was done.
    ///
    /// If group is MachineState and state is Startup, nothing will happen
    /// except for timeout cancellation.
    /// If not, this indicates an error and caller->cancel() is called (if not nullptr).
    /// @param[in] group    Function Group that changed state.
    /// @param[in] state    New state of the Function Group.
    /// @param[in] cause    For the startup state starter this argument doesn't do anything.
     void FuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state, ::bosch::vrte::exm::StateClientResult& cause) override;

     /// @brief Callback invoked by TimeoutServer to notify that time's up.
     ///
     /// Calls caller->cancel() (if not nullptr).
     /// @param[in] userData Not used.
    void TimeoutNotification(void* userData) override;


    /// @brief Set the error Cause for Machine State initial transition
    /// @param[in] fgm      Reference to FuncGroupManager to actually start the transition.
    /// @return OK if request was successfully dispatched, else some error code.
    StdReturnType SetMachineFGStartupResult(IFuncGroup& fgm) const;

 private:
     utils::Expectations& waitForStartup;
     utils::ITimeout* timeout;   ///< Pointer to start and cancel timeout.
     FuncGroupId machineStateId; ///< Remember internal ID of group "MachineState" to simplify check
                                 ///< for success.
     FuncGroupStateId
        startupStateId;              ///< Remember internal ID of state "Startup" to simplify check for success.
     rep::ICriticalError& icriterror; ///< Interface to error reporting
    ::bosch::vrte::exm::StateClientResult 
        machineFGStartupErrorCause;  ///< Cause for the transition error of Machine State initial transition
};

} // namespace em
} // namespace exm

#endif // STARTUPSTATESTARTER_HPP_
