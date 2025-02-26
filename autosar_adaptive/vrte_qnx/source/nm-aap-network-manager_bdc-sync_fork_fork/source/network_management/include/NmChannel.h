//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMCHANNEL_H_INCLUDED
#define NMCHANNEL_H_INCLUDED

#include <ModeFsm.h>
#include <NetworkModeState.h>
#include <NmChannelConfig.h>
#include <NmMessage.h>
#include <NmStateMachine.h>
#include <PrepareSleepModeState.h>
#include <SleepModeState.h>
#include <memory>

namespace nm
{
/// @brief: Physical Network channel
class CNmChannel : public CNmStateMachine
{
public:
    class CNmMessageReceivedHandler : public CNmMessage::CNmMessageReceivedHandler
    {
    public:
        CNmMessageReceivedHandler(CNmChannel& f_sm) : CNmMessage::CNmMessageReceivedHandler{}, m_sm(f_sm){};
        ~CNmMessageReceivedHandler() override{};
        // rule of five
        CNmMessageReceivedHandler()                                            = delete;
        CNmMessageReceivedHandler(const CNmMessageReceivedHandler&)            = delete;
        CNmMessageReceivedHandler(CNmMessageReceivedHandler&&)                 = delete;
        CNmMessageReceivedHandler& operator=(const CNmMessageReceivedHandler&) = delete;
        CNmMessageReceivedHandler& operator=(CNmMessageReceivedHandler&&)      = delete;

        void onNotified(const CNmMessageData& f_message) override;

    private:
        CNmChannel& m_sm;
    };

    class CNmMessageSentHandler : public CNmMessage::CNmMessageSentHandler
    {
    public:
        CNmMessageSentHandler(CNmChannel& f_sm) : CNmMessage::CNmMessageSentHandler{}, m_sm(f_sm){};
        ~CNmMessageSentHandler() override{};
        // rule of five
        CNmMessageSentHandler()                                        = delete;
        CNmMessageSentHandler(const CNmMessageSentHandler&)            = delete;
        CNmMessageSentHandler(CNmMessageSentHandler&&)                 = delete;
        CNmMessageSentHandler& operator=(const CNmMessageSentHandler&) = delete;
        CNmMessageSentHandler& operator=(CNmMessageSentHandler&&)      = delete;

        void onNotified(const CNmMessageData& f_message) override;

    private:
        CNmChannel& m_sm;
    };

public:
    CNmChannel(const CNmChannelConfig& f_config, CNmMessage& f_msg);
    ~CNmChannel() override;

    // rule of five
    CNmChannel()                             = delete;
    CNmChannel(const CNmChannel&)            = delete;
    CNmChannel(CNmChannel&&)                 = delete;
    CNmChannel& operator=(const CNmChannel&) = delete;
    CNmChannel& operator=(CNmChannel&&)      = delete;

    void initialize() override;
    void terminate() override;
    ENmStateType getCurrentState() override;
    void setRequestedState(ENmStateType f_requestedState) override;
    ENmStateType updateState() override;
    void onNmMessageReceived(const CNmMessageData& f_message) override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void onNmMessageSent(const CNmMessageData&) override;
    void getLocalNodeIdentifier(ara::core::Vector<uint8_t>& f_identifiers) override;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    void addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>& f_handler) override;
    void removeNmMessageReceivedHandler() override;
    void requestedStateUpdateCallback(const bool f_requestedState);

protected:
    static ENmStateType convertStateType(ENetworkMode f_stateType);

protected:
    /* RULECHECKER_comment(1, 13, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    CNmChannelConfig m_cnConfig;
    CSleepModeState m_sleepMode;
    CPrepareSleepModeState m_prepareSleepMode;
    CNetworkModeState m_networkMode;
    CModeFsm m_modeFsm;
    ENmStateType m_internalRequestedState;
    bool m_nmMessageSent;
    bool m_nmMessageCame;
    CNmMessage& m_nmMessage;
    std::shared_ptr<CNmMessageReceivedHandler> m_nmMessageReceivedHandler;
    std::shared_ptr<CNmMessageSentHandler> m_nmMessageSentHandler;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Vector<std::function<void(const CNmMessageData&)>> m_nmMessageReceivedHandlerList;
};
} // namespace nm

#endif
