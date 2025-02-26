//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      UcmReceiverTrigger.hpp
/// @brief     Declaration/Definition of UcmReceiverTrigger
/// @author    Sabir Mandal
//=============================================================================
#ifndef UCMTRIGGERREVEIVER_HPP_INCLUDED
#define UCMTRIGGERREVEIVER_HPP_INCLUDED

#ifdef __UCM_TRIGGER__      //header not used, if UCM trigger not needed.
#include "exm/ucm/ipc/exm_server.h"
#include "exm/ucm/ipc/exm_client.h"
#include "utils/Thread.hpp"
#include "mfe/ManifestFrontEnd.hpp"

namespace exm
{

namespace em
{

using namespace bosch::vrte::exm::ucm::ipc;
using namespace std;
/// @brief helper class to facilitate the ucm trigger reception and callback.
class UcmTriggerReceiver : public utils::IThread
{
    public:

    /// @brief Default constructor deleted.
    UcmTriggerReceiver(mfe::ManifestFrontEnd& mfe_);

    /// @brief: Empty destructor
    ~UcmTriggerReceiver() override;

    /// @brief prevent copy construction
    UcmTriggerReceiver(const UcmTriggerReceiver& other) = delete;

    /// @brief prevent copy assignment
    UcmTriggerReceiver& operator=(const UcmTriggerReceiver& other) = delete;

    // rule of five
    UcmTriggerReceiver(UcmTriggerReceiver&& other) = delete;
    UcmTriggerReceiver& operator=(UcmTriggerReceiver&& other) = delete;

    StdReturnType Join();
    StdReturnType cancel() const;
    ///@brief Polling for Ucm message queue.
    StdReturnType PollUcmMsgQueue();

    ///@brief Disengaging the UCM message queue.
    static void TerminateUcmMsgQueue();

    private:

    /// @brief Reference to ILoaderRegistrar implementation (actual mfe).
    mfe::ManifestFrontEnd& mfe;

    ///@brief Variable to check if ucm thread has been initialized.

    bool isInitialized;

    ///@brief Reparse the ecucfg configuration.
    ///@param[in] act action received from ucm
    ///@param[in] msg msg received from ucm
    ///@return return true if reparse success else false.
    bool exm_reparse(const EXM_Message::Action& act, const std::string& msg);

    /// @brief Handles the received requests
    void routine() override;
    utils::Thread listenerThread;   ///< A thread to read the channels for incoming requests.

};

} // namespace em

} // namespaceUCMTRIGGERREVEIVER_HPP_INCLUDED exm

#endif // __UCM_TRIGGER__

#endif // UCMTRIGGERREVEIVER_HPP_INCLUDED

