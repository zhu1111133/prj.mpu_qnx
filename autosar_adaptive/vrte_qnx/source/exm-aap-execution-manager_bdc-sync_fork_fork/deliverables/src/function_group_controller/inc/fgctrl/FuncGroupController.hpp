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
/// @file      FuncGroupController.hpp
/// @brief     Declaration of FuncGroupController class
/// @author    baetz
//====================================================================================
#ifndef EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED
#define EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED

#include <poll.h>
#include <atomic>

#include "apl/IAppInstPropertiesAccessor.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "fgctrl/FuncGroupControllerConfig.hpp"
#include "fgctrl/FuncGroupRequestContainer.hpp"
#include "fgm/IFuncGroup.hpp"
#include "fgm/IFuncGroupNotificator.hpp"
#include "msm/ISpecialStateTransitionCheck.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "rep/ICriticalError.hpp"
#include "utils/MachineFGData.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Thread.hpp"

namespace exm
{

/// @brief Class to handle the ExM-external communication with entities wishing to change or read Function Group States.
/// It is the counterpart of FuncGroupClient within ExM.
/// Locking of internal states (i.e. using Mutexes) is not used.
/// Instead, requests and notifications are processed consecutively by queuing incoming notifications in a dedicated pipc channel.
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class FuncGroupController : public IFuncGroupNotificator, public utils::IThread
{
public:
    /// @brief Constructor
    /// @param funcGroupManager_ Reference to the FuncGroupManager which is invoked.
    /// @param translator_ Reference to the unit which translates external to internal IDs.
    /// @param errorReporter_ See description of ICriticalError
    FuncGroupController(
            IFuncGroup& funcGroupManager_,
            fga::IFuncGroupUniqueIdTranslator& translator_,
            msm::ISpecialStateTransitionCheck& itranscheck,
            rep::ICriticalError& errorReporter_,
            apl::IAppInstPropertiesAccessor& processAccessor_);

    /// @brief Destructor
    /// Tries to clean up by stopping the internal read thread.
    ~FuncGroupController() override;

    /// @brief No copy constructor needed.
    FuncGroupController(const FuncGroupController&) = delete;

    /// @brief No copy assignment operator needed.
    FuncGroupController& operator=(const FuncGroupController&) = delete;

    // rule of five
    FuncGroupController(FuncGroupController&&) = delete;
    FuncGroupController& operator=(FuncGroupController&&) = delete;

    /// @brief External initialization call to start operation.
    /// @return OK on success, an error code if initialization of the controller fails.
    StdReturnType StartWaitingForRequests();

    /// @brief Implementation of notification call.
    /// This method is not called directly from external.
    /// Instead, it is called indirectly after a notification was received via the pipc channel.
    /// It looks up the request by FunctionGroup and passes state information to the
    /// request, if found.
    /// @param group    The FunctionGroup for which this notification is.
    /// @param state    The new state of the FunctionGroup.
    void FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state) override;

    /// @brief Implementation of notification call.
    /// This method is not called directly from external.
    /// Instead, it is called indirectly after a notification was received via the pipc channel.
    /// It looks up the request by FunctionGroup and passes state information to the
    /// request, if found.
    /// @param[in] group    The FunctionGroup for which this notification is.
    /// @param[in] state    The new state of the FunctionGroup.
    /// @param cause    The cause if any for failure
    void
    FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause) override;

    /// @brief Cancels the FGCTRL read thread.
    /// @return OK on success, an error code if something failed.
    void Cancel();

    /// @brief Try to join the spawned read thread.
    /// Works only after Cancel was called.
    /// @return OK on success, an error code if something failed.
    StdReturnType Join();

private:
    /// @brief Helper class to ensure notifications do not interfere with requests that are currently processed.
    /// An instance of this class is forwarded to FuncGroupManager to direct the callback to.
    /// On reception of a notification, it puts it in a PipcMessageSTM structure and sends it to itself using the internClient socket.
    /// Upon calling ProcessNotifications, the messages from the internClient socket are being read and the "real" receiver is notified.
    class NotificationHelper : public IFuncGroupNotificator
    {
    public:
        /// @brief Constructor, initializes the error reporter.
        /// @param errorReporter_ See description of ICriticalError
        NotificationHelper(rep::ICriticalError& errorReporter_);

        /// @brief Destructor, closes socket.
        ~NotificationHelper() override;

        /// @brief No copy constructor needed.
        NotificationHelper(const NotificationHelper&) = delete;

        /// @brief No copy assignment operator needed.
        NotificationHelper& operator=(const NotificationHelper&) = delete;

        // rule of five
        NotificationHelper(NotificationHelper&&) = delete;
        NotificationHelper& operator=(NotificationHelper&&) = delete;

        /// @brief Implementation of the FuncGroupStateChanged call.
        /// Puts the information in a message and forwards it to the internal socket.
        /// @param group    The FunctionGroup for which this notification is.
        /// @param state    The new state of the FunctionGroup.
        void FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state) override;

        /// @brief Implementation of the FuncGroupStateChanged call.
        /// Puts the information in a message and forwards it to the internal socket.
        /// @param group    The FunctionGroup for which this notification is.
        /// @param state    The new state of the FunctionGroup.
        /// @param cause    The cause for failure if any
        void
        FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause) override;

        /// @brief With this call, the internal socket is checked for messages, which
        /// are parsed and used to notify the real receiver.
        /// @param receiver The real receiver of the notification call.
        void ProcessNotifications(IFuncGroupNotificator& receiver);

    private:
        pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true>
                internClient; ///< Socket for reading the internal messages.
        pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> internServer;
        rep::ICriticalError& errorReporter; ///< Reference to critical error reporting component.
    };

    NotificationHelper notificationHelper; ///< Instance of the NotificationHelper class.

    IFuncGroup& funcGroupManager; ///< Reference to FuncGroupManager to call GetState and SetState.

    fga::IFuncGroupUniqueIdTranslator& translator; ///< Reference to the unit which converts internal and external Function Group and
                                                   ///< Function Group State IDs (i.e. strings and numbers).

    rep::ICriticalError& errorReporter; ///< Reference to critical error reporting component.

    msm::ISpecialStateTransitionCheck& machineStateManager; ///< Interface to trigger machine shutdown and restart

    utils::PipcChannelSTM channel; ///< The channel which can receive external SetState and GetState requests.

    FuncGroupRequestContainer requestContainer; ///< Container to retrieve new and find currently active FuncGroupRequest elements.

    utils::Thread readThread; ///< A thread to read the channels for incoming requests.

    std::atomic<bool> finishLoop; ///< Shared state used to shut down the read thread on destruction.

    bool isInitialized; ///< Variable to check if FGCTRL has been initialized.

    apl::IAppInstPropertiesAccessor& processAccessor; ///< Reference to the access process info

    /// @brief Call executed in the read thread.
    void routine() override;

    /// @brief Called to handle incoming messages on the external channel.
    void HandleIncomingMessages();

    /// @brief Called to handle incoming Get or Set State requests.
    void HandleStateRequests();

    /// @brief Called to handle incoming Set State requests.
    /// @traceid{SWS_EM_02549}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param baseMsg The received message.
    /// @param channel The channel on which this message was received.
    void HandleSetStateMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel);

    /// @brief Called to handle incoming Get State requests.
    /// @param baseMsg The received message.
    /// @param channel The channel on which this message was received.
    void HandleGetStateMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel);

    /// @brief Called to handle incoming GetExecutionError requests.
    /// @param baseMsg The received message.
    /// @param channel The channel on which this message was received.
    void HandleGetExecutionErrorMessage(const PipcMessageSTM& request, utils::PipcChannelSTM& channel);

    /// @brief Implementation of notification call.
    /// The duplicated logic within the FuncGroupStateChanged methods.
    /// @param[in] group    The FunctionGroup for which this notification is.
    /// @return Pointer to the relevant function group request if found, nullptr otherwise.
    FuncGroupRequest* FuncGroupStateChangedInternal(const FuncGroupId group);
};

} // namespace exm

#endif // EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED
