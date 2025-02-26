//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupController.hpp
/// @brief     Declaration of FuncGroupController class
/// @author    baetz
//=============================================================================
#ifndef EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED
#define EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED

#include <poll.h>

#include "utils/StdReturnType.hpp"
#include "utils/Thread.hpp"
#include "utils/Pipe.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "fgm/IFuncGroupNotificator.hpp"
#include "fgm/IFuncGroup.hpp"
#include "fgctrl/FuncGroupControllerConfig.hpp"
#include "fgctrl/FuncGroupRequestContainer.hpp"
#include "fgchnl/FuncGroupMessage.hpp"
#include "rep/ICriticalError.hpp"
#include "msm/ISpecialStateTransitionCheck.hpp"
#include "utils/Channel.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"

namespace exm
{

/// @brief Class to handle the ExM-external communication with entities wishing to change or read Function Group States.
///
/// It is the counterpart of FuncGroupClient within ExM.
/// Locking of internal states (i.e. using Mutexes) is not used.
/// Instead, requests and notifications are processed consecutively by queuing incoming notifications in a dedicated pipe.
class FuncGroupController : public IFuncGroupNotificator, public utils::IThread
{
public:
    /// @brief Constructor
    ///
    /// @param funcGroupManager Reference to the FuncGroupManager which is invoked.
    /// @param translator Reference to the unit which translates external to internal IDs.
    /// @param errorReporter_ See description of ICriticalError
    FuncGroupController(IFuncGroup& funcGroupManager,
            fga::IFuncGroupUniqueIdTranslator& translator, msm::ISpecialStateTransitionCheck& itranscheck, rep::ICriticalError& errorReporter_, apl::IAppInstPropertiesAccessor& processProperties_);

    /// @brief Destructor
    ///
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
    ///
    /// @param fdPairs              List of file descriptors, which are pairs for bidirectional communication with FuncGroupClients.
    /// @param nrOfDescriptorPairs  Nr of descriptor pairs.
    /// @param internalPipe Information about requests is stored
    /// @return OK on success, an error code if initialization of the controller fails.
    StdReturnType StartWaitingForRequests(FileDesc fdPairs[],
            uint32_t nrOfDescriptorPairs, const utils::Pipe& internalPipe);

    /// @brief Implementation of notification call.
    ///
    /// This method is not called directly from external.
    /// Instead, it is called indirectly after a notification was received via pipe.
    /// It looks up the request by FunctionGroup and passes state information to the
    /// request, if found.
    ///
    /// @param group    The FunctionGroup for which this notification is.
    /// @param state    The new state of the FunctionGroup.
    void FuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state) override;

    /// @brief Implementation of notification call.
    ///
    /// This method is not called directly from external.
    /// Instead, it is called indirectly after a notification was received via pipe.
    /// It looks up the request by FunctionGroup and passes state information to the
    /// request, if found.
    ///
    /// @param[in] group    The FunctionGroup for which this notification is.
    /// @param[in] state    The new state of the FunctionGroup.
    /// @param cause    The cause if any for failure
    void FuncGroupStateChanged(
        const FuncGroupId& group,
        const FuncGroupStateId& state,
        ::bosch::vrte::exm::StateClientResult& cause) override;

    /// @brief Cancels the FGCTRL read thread.
    ///
    /// @return OK on success, an error code if something failed.
    void Cancel();

    /// @brief Try to join the spawned read thread.
    /// Works only after Cancel was called.
    ///
    /// @return OK on success, an error code if something failed.
    StdReturnType Join();

private:

    /// @brief Message to queue incoming state change notifications.
    class StateChangedMsg: public IChannelMessage
    {
    public:
        /// @brief Ctor to set message content.
        /// @param fg    The FunctionGroup for which this notification is.
        /// @param fgState    The new state of the FunctionGroup.
        StateChangedMsg(FuncGroupId fg, FuncGroupStateId fgState);

        /// @brief Ctor to set message content.
        /// @param fg    The FunctionGroup for which this notification is.
        /// @param fgState    The new state of the FunctionGroup.
        /// @param cause    The cause if any for failures
        StateChangedMsg(FuncGroupId fg, FuncGroupStateId fgState, ::bosch::vrte::exm::StateClientResult cause);

        /// @brief Default ctor for reading a message.
        StateChangedMsg();

        /// @brief Destructor: Empty.
        ~StateChangedMsg() override;

        /// @brief No copy constructor needed.
        StateChangedMsg(const StateChangedMsg&) = delete;

        /// @brief No copy assignment operator needed.
        StateChangedMsg& operator=(const StateChangedMsg&) = delete;

        // rule of five
        StateChangedMsg(StateChangedMsg&&) = delete;
        StateChangedMsg& operator=(StateChangedMsg&&) = delete;

        /// @brief Returns msgBuffer.
        /// @return Header of the buffer
        uint8_t* GetHeaderBuffer() override;

        /// @brief Returns size of entire buffer.
        /// @return Size of the header
        uint32_t GetHeaderSize() const override;

        /// @brief Reads out entire message, i.e ID, group and state.
        /// @return See description of StdReturnType
        StdReturnType ParseHeader() override;

        /// @return Returns end of msgBuffer.
        uint8_t* GetPayloadBuffer() override;

        /// @return Returns 0
        uint32_t GetPayloadSize() const override;

        /// @return OK
        StdReturnType ParsePayload() override;

        /// @return Returns msgBuffer.
        const uint8_t* GetMessage() const override;

        /// @return Entire msg size.
        uint32_t GetMessageSize() const override;

        /// Serializes messageId, as well as group and state into msgBuffer.
        ///
        ///  @return OK on success, GENERAL_ERROR if serialization failed, which is virtually impossible.
        StdReturnType PrepareMessage() override;

        FuncGroupId group;  ///< Function group transported in this message.

        FuncGroupStateId state;     ///< Function group state transported in this message.

        ::bosch::vrte::exm::StateClientResult cause;

    private:
        static constexpr uint8_t messageId = 0xAAU; ///< A simple message id for basic message checking.
        static constexpr uint32_t messageSize = sizeof(messageId) + sizeof(group) + sizeof(state) + sizeof(cause);  ///< Static determination of message size.
        uint8_t msgBuffer[messageSize]; ///< Buffer to hold the serialized message.
    };

    /// @brief Helper class to ensure notifications do not interfere with requests that are currently processed.
    ///
    /// In instance of this class is forwarded to FuncGroupManager to direct the callback to.
    /// On reception of a notification, it puts it in a StateChangedMsg and sends it to itself using the sendToSelf channel.
    /// On calling ProcessNotifications, the sendToSelf channel is read and the "real" receiver is notified.
    class NotificationHelper: public IFuncGroupNotificator
    {
    public:
        /// @brief Ctor, invalidates file descriptors.
        /// @param errorReporter_ See description of ICriticalError
        NotificationHelper(rep::ICriticalError& errorReporter_);
        /// @brief Dtor, closes file descriptors.
        ~NotificationHelper() override;

        /// @brief No copy constructor needed.
        NotificationHelper(const NotificationHelper&) = delete;

        /// @brief No copy assignment operator needed.
        NotificationHelper& operator=(const NotificationHelper&) = delete;

        // rule of five
        NotificationHelper(NotificationHelper&&) = delete;
        NotificationHelper& operator=(NotificationHelper&&) = delete;

        /// @brief Implementation of the FuncGroupStateChanged call.
        ///
        /// Puts the information in a message and forwards it to the internal sendToSelf channel.
        /// @param group    The FunctionGroup for which this notification is.
        /// @param state    The new state of the FunctionGroup.
        void FuncGroupStateChanged(const FuncGroupId& group, const FuncGroupStateId& state) override;

        /// @brief Implementation of the FuncGroupStateChanged call.
        ///
        /// Puts the information in a message and forwards it to the internal sendToSelf channel.
        /// @param group    The FunctionGroup for which this notification is.
        /// @param state    The new state of the FunctionGroup.
        /// @param cause    The cause for failure if any
        void FuncGroupStateChanged(
            const FuncGroupId& group,
            const FuncGroupStateId& state,
            ::bosch::vrte::exm::StateClientResult& cause) override;

        /// @brief Creates a pipe and initializes the sendToSelf channel.
        /// @param internalPipe Pipe from which the required data comes from
        /// @return OK on success, an error code otherwise.
        StdReturnType Initialize(const utils::Pipe& internalPipe);

        /// @brief With this call, the internal channel is checked for messages, which
        /// are parsed and used to notify the real receiver.
        /// @param receiver The real receiver of the notification call.
        void ProcessNotifications(IFuncGroupNotificator& receiver);
    private:
        Channel sendToSelf;    ///< A channel to queue notification messages and allow polling for availability together with external messages.
        rep::ICriticalError& errorReporter;     ///< Reference to critical error reporting component.
    };

    NotificationHelper notificatonHelper;   ///< Instance of the NotificationHelper class.

    IFuncGroup& funcGroupManager; ///< Reference to FuncGroupManager to call GetState and SetState.

    fga::IFuncGroupUniqueIdTranslator& translator;   ///< Reference to the unit which converts internal and external Function Group and Function Group State IDs (i.e. strings and numbers).

    rep::ICriticalError& errorReporter;     ///< Reference to critical error reporting component.

    msm::ISpecialStateTransitionCheck& machineStateManager;  ///< Interface to trigger machine shutdown and restart

    Channel channels[fgctrl::config::maxNrOfSupportedChannels];    ///< The channels which can receive external SetState and GetState requests.

    pollfd readDescriptors[fgctrl::config::maxNrOfSupportedChannels + 1U]; ///< List of POSIX structures to poll file descriptors. +1 is for notifications.

    uint32_t nrOfUsedChannels;  ///< The real number of used descriptors. Set when StartWaitingForRequests is called.

    FuncGroupRequestContainer requestContainer; ///< Container to retrieve new and find currently active FuncGroupRequest elements.

    utils::Thread readThread;   ///< A thread to read the channels for incoming requests.

    bool finishLoop;    ///< Shared state used to shut down the read thread on destruction.

    bool isInitialized;  ///< Variable to check if FGCTRL has been initialized.

    apl::IAppInstPropertiesAccessor& processAccessor; ///< Reference to the access process info

    /// @brief Call executed in the read thread.
    void routine() override;

    /// @brief Called to handle incoming Get or Set State requests.
    void HandlePendingRequests();

    /// @brief Called to handle incoming Get or Set State requests.
    ///
    /// @param channelNr The channel for which a request shall be handled.
    void HandleStateRequests(uint32_t channelNr);

    /// @brief Called to handle incoming Set State requests.
    /// @traceid{SWS_EM_02549}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param baseMsg The partly parsed message.
    /// @param channel The channel on which this message was received.
    void HandleSetStateMessage(const FuncGroupMessage& baseMsg,
            Channel& channel);

    /// @brief Called to handle incoming Get State requests.
    ///
    /// @param baseMsg The partly parsed message.
    /// @param channel The channel on which this message was received.
    void HandleGetStateMessage(const FuncGroupMessage& baseMsg,
            Channel& channel);

    /// @brief Static method to serve as entry point for the read thread.
    /// Passes "this" to the thread.
    /// As it is the only thread working on the object's data, no internal protection
    /// is required.
    /// @param[in] argument Void pointer used to pass the class itself to the thread.
    static void* StartReadThread(void* argument);

    /// @brief Called to handle incoming GetExecutionError requests.
    ///
    /// @param baseMsg The partly parsed message.
    /// @param channel The channel on which this message was received.
    void HandleGetExecutionErrorMessage(const FuncGroupMessage& baseMsg,
            Channel& channel);

    /// @brief Implementation of notification call.
    ///
    /// The duplicated logic within the FuncGroupStateChanged methods.
    ///
    /// @param[in] group    The FunctionGroup for which this notification is.
    /// @return Pointer to the relevant function group request if found, nullptr otherwise.
    FuncGroupRequest* FuncGroupStateChangedInternal(const FuncGroupId &group);

};

} // namespace exm

#endif // EXM_FUNCGROUPCONTROLLER_HPP_INCLUDED
