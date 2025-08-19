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
/// @file      UcmTriggerReceiver.hpp
/// @brief     Declaration/Definition of UcmTriggerReceiver
/// @author    Sabir Mandal
//====================================================================================
#ifndef UCMTRIGGERREVEIVER_HPP_INCLUDED
#define UCMTRIGGERREVEIVER_HPP_INCLUDED

#include "ucm/ipc/ipc_server.h"
#include "ucm/ipc/message.h"
#include "ucm/ipc/ipc_client.h"

#include "utils/Thread.hpp"
#include "mfe/ManifestFrontEnd.hpp"

#include <atomic>

namespace exm
{

namespace em
{

using namespace bosch::vrte::ucm::ipc;
using namespace std;
/// @brief helper class to facilitate the ucm trigger reception and callback.
class UcmTriggerReceiver : public utils::IThread
{
public:
    /// @brief Default constructor deleted.
    UcmTriggerReceiver(mfe::ManifestFrontEnd& mfe_);

    /// @brief: Empty destructor
    ~UcmTriggerReceiver() override = default;

    /// @brief prevent copy construction
    UcmTriggerReceiver(const UcmTriggerReceiver& other) = delete;

    /// @brief prevent copy assignment
    UcmTriggerReceiver& operator=(const UcmTriggerReceiver& other) = delete;

    // rule of five
    UcmTriggerReceiver(UcmTriggerReceiver&& other) = delete;
    UcmTriggerReceiver& operator=(UcmTriggerReceiver&& other) = delete;

    StdReturnType Join();
    StdReturnType cancel();
    ///@brief Polling for Ucm message queue.
    StdReturnType PollUcmMsgQueue();

    ///@brief Disengaging the UCM message queue.
    void TerminateUcmMsgQueue();

private:
    /// @brief Reference to ILoaderRegistrar implementation (actual mfe).
    mfe::ManifestFrontEnd& mfe;

    ///@brief Variable to check if ucm thread has been initialized.

    bool isInitialized;

    ///@brief Reparse the ecucfg configuration.
    ///@param[in] act action received from ucm
    ///@param[in] msg msg received from ucm
    ///@return return true if reparse success else false.
    bool exm_reparse(const Message::Action act, const Message::UpdateContext updateCtx, const ara::core::StringView& msg);

    /// @brief Handles the received requests
    void routine() override;
    utils::Thread listenerThread; ///< A thread to read the channels for incoming requests.
    std::unique_ptr<IPC_Server> server{};
    std::atomic<bool> shouldStop;
    bool m_isUCMRollbackFail;
};

} // namespace em

} // namespace exm


#endif // UCMTRIGGERREVEIVER_HPP_INCLUDED
