//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ExecutionManagerFull.hpp
/// @brief     Declaration/Definition of ExecutionManagerFull
/// @author    Bastian Baetz
//=============================================================================

#ifndef EXECUTIONMANAGERFULL_HPP_INCLUDED
#define EXECUTIONMANAGERFULL_HPP_INCLUDED

#include "em/StartupStateStarter.hpp"
#include "em_base/ExecutionManagerBase.hpp"
#include "fgctrl/FuncGroupController.hpp"
#include "fgm/FuncGroupManager.hpp"
#include "msm/MachineStateManager.hpp"
#include "utils/Expectations.hpp"
#include "utils/Pipe.hpp"

#ifdef __UCM_TRIGGER__
#include "exm/ucm/ipc/exm_server.h"
#include "em/UcmTriggerReceiver.hpp"
#endif

#include <thread>


namespace exm
{

namespace cfgldr
{
class ConfigLoader;
}

namespace em
{
#ifdef __UCM_TRIGGER__
using namespace bosch::vrte::exm::ucm::ipc;
#endif

/// @brief Implementation of all-featured Execution Manager
/// Extends the base with Adaptive AUTOSAR function group management,
/// including commanding capabilities via StateClient, startup
/// to MachineState Startup and Shutdown/Restart handling.
class ExecutionManagerFull : public ExecutionManagerBase
{
public:
    /// @brief Constructor
    /// @param[in]  timeoutServer Reference to TimeoutServer object
    explicit ExecutionManagerFull(utils::ITimeoutServer& timeoutServer);

    /// @brief Destructor.
    ~ExecutionManagerFull() override;

    /// @brief No copy constructor needed.
    ExecutionManagerFull(const ExecutionManagerFull&) = delete;

    /// @brief No copy assignment operator needed.
    ExecutionManagerFull& operator=(const ExecutionManagerFull&) = delete;

    // rule of five
    ExecutionManagerFull(ExecutionManagerFull&&) = delete;
    ExecutionManagerFull& operator=(ExecutionManagerFull&&) = delete;

protected:
    /// @brief Implementation of the user mode startup method.
    /// Starts all elements for FGM handling.
    /// @return OK if all threads are successfully started, FATAL_ERROR else.
    StdReturnType StartEMUserMode() override;

    /// @brief Cancels all user mode components.
    /// @return OK if cancellation was successful, GENERAL_ERROR else.
     StdReturnType CancelEMUserMode() override;

     /// @brief Joins all user mode components.
     /// @return OK if joining was successful, GENERAL_ERROR else.
     StdReturnType JoinEMUserMode() override;

     /// @brief Extension to base class argument passing
     /// @param[in] selection The argument identified by getopt.
     /// @return OK if all arguments where successfully parsed, INVALID_ARGUMENTS else.
     StdReturnType ParseMoreArguments(const Integer selection) override;

     /// @subclass extension for help message printed on the screen.
     /// @return A string pointer if needed, nullptr else.
     const char* GetSubclassHelpMessage() override;

     /// @brief Extend the option string from the subclass
     /// @param[in] optString  The array to put additional short opts.
     /// @param[in] maxSize Maximum size of the array for error checking.
     /// @return OK on success, an error code on failure.
     StdReturnType ExtendOptString(OptString& opt_string) override;

     FuncGroupManager fgmObj;         ///< FuncGroupManager object
     msm::MachineStateManager msmObj; ///< handles machine shutdown and restart
     FuncGroupController fgctrlObj;   ///< FuncGroupController object
     utils::Expectations
         waitForStartup;                 ///< Condition variable used for synchronizing startup with main thread.
     StartupStateStarter startupStarter; ///< StartupStateStarter object

#ifdef __UCM_TRIGGER__
    UcmTriggerReceiver ucmTgrRecv;
#endif

private:
    /// @brief Start FunctionGroup Control
    /// @param[in] RxPipe  Rx pipe for fgctrl.
    /// @param[in] TxPipe  Tx pipe for fgctrl.
    /// @param[in] internalPipe  Internal pipe for fgctrl.
    /// @return StdReturnType
    /// @retval OK = success
    /// @retval GENERAL_ERROR = general error
    StdReturnType StartFgctrl(
        const utils::Pipe& RxPipe, const utils::Pipe& TxPipe, const utils::Pipe& internalPipe);

    /// @brief Get the pipes for a given role
    /// @param[in] earlyAppAccess  app accessor
    /// @param[in] fdsRef  Reference to the file descriptor server
    /// @param[in] role  App Role
    /// @param[in] rxPipe  pipe for receiving
    /// @param[in] rxPipeName  name for the rxPipe
    /// @param[in] txPipe  pipe for sending
    /// @param[in] txPipeName  name for the txPipe
    /// @return StdReturnType
    static StdReturnType PipesForRole(
        em::IEarlyAppAccessor& earlyAppAccess,
        fds::FileDescriptorServer& fdsRef,
        utils::AppRole role,
        utils::Pipe& rxPipe,
        const char* rxPipeName,
        utils::Pipe& txPipe,
        const char* txPipeName);

    /// @brief Configure Pipes for fgctrl
    /// @param[in] mfeRef  Reference to the mfe
    /// @param[in] fdsRef  Reference to the file descriptor server
    /// @param[out] RxPipe  Rx pipe for fgctrl.
    /// @param[out] TxPipe  Tx pipe for fgctrl.
    /// @param[out] internalPipe  Internal pipe for fgctrl.
    /// @return StdReturnType
    static StdReturnType ConfigurePipesOfFgCtrl(
        mfe::ManifestFrontEnd& mfeRef,
        fds::FileDescriptorServer& fdsRef,
        utils::Pipe& RxPipe,
        utils::Pipe& TxPipe,
        utils::Pipe& internalPipe);

    /// @brief Configure Pipes for fgctrl and cfg
    /// @param[out] RxPipe  Rx pipe for fgctrl.
    /// @param[out] TxPipe  Tx pipe for fgctrl.
    /// @param[out] internalPipe  Internal pipe for fgctrl.
    /// @param[out] skipFgCtrl  bit is set if fctrl shall be skipped.
    /// @return StdReturnType
    StdReturnType ConfigurePipes(
        utils::Pipe& fgCtrlRxPipe,
        utils::Pipe& fgCtrlTxPipe,
        utils::Pipe& fgCtrlInternalPipe,
        bool& skipFgCtrl);

    /// @brief Starts fgctrl and cfg services
    /// @remark
    /// @traceid{SWS_EM_01000}@tracestatus{implemented}
    /// @uptrace{RS_EM_00100}
    /// @traceid{SWS_EM_01023}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param[in] RxPipe  Rx pipe for fgctrl.
    /// @param[in] TxPipe  Tx pipe for fgctrl.
    /// @param[in] internalPipe  Internal pipe for fgctrl.
    /// @param[in] skipFgCtrl shall be set if fctrl shall be skipped.
    /// @return StdReturnType
    StdReturnType StartServices(
        const utils::Pipe& fgCtrlRxPipe,
        const utils::Pipe& fgCtrlTxPipe,
        const utils::Pipe& fgCtrlInternalPipe,
        const bool skipFgCtrl);

#ifdef __UCM_TRIGGER__
    ///@brief Initiate the trigger from ucm
    ///@return StdReturnType
    StdReturnType UcmTrigger();
#endif

    uint32_t timeoutValue; ///< @brief The initial startup timeout value in ms.
    static constexpr uint32_t MAX_NUMBER_OF_DIGIT_IN_A_U32INT
        = 10U; ///< @brief Maximum number of digits in a uint32 variable

    static const char* helpMessageExtension; ///< @brief Help message to be printed on the screen.
    static const char* optStringExtension;   ///< @brief Option string extension.
   
};

} // namespace em
} // namespace exm

#endif // EXECUTIONMANAGERFULL_HPP_INCLUDED
