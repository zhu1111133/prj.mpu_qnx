//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMPNSTATEMACHINE_H_INCLUDED
#define NMPNSTATEMACHINE_H_INCLUDED

#include <NmMessage.h>
#include <NmPartialStateMachineConfig.h>
#include <NmStateMachine.h>
#include <ara/core/vector.h>
#include <memory>

namespace nm
{

enum class ENmPnRequestType : std::uint32_t
{
    none,
    request,
    release,
};

/// @brief: Physical Network channel
class CNmPnStateMachine : public CNmStateMachine
{
public:
    class CNmMessageReceivedHandler : public CNmMessage::CNmMessageReceivedHandler
    {
    public:
        CNmMessageReceivedHandler(CNmPnStateMachine& f_sm) : CNmMessage::CNmMessageReceivedHandler{}, m_sm(f_sm){};
        ~CNmMessageReceivedHandler() override{};
        // rule of five
        CNmMessageReceivedHandler()                                            = delete;
        CNmMessageReceivedHandler(const CNmMessageReceivedHandler&)            = delete;
        CNmMessageReceivedHandler(CNmMessageReceivedHandler&&)                 = delete;
        CNmMessageReceivedHandler& operator=(const CNmMessageReceivedHandler&) = delete;
        CNmMessageReceivedHandler& operator=(CNmMessageReceivedHandler&&)      = delete;
        /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
        void onNotified(const CNmMessageData&) override;

    private:
        CNmPnStateMachine& m_sm;
    };

    class CNmMessageSentHandler : public CNmMessage::CNmMessageSentHandler
    {
    public:
        CNmMessageSentHandler(CNmPnStateMachine& f_sm) : CNmMessage::CNmMessageSentHandler{}, m_sm(f_sm){};
        ~CNmMessageSentHandler() override{};
        // rule of five
        CNmMessageSentHandler()                                        = delete;
        CNmMessageSentHandler(const CNmMessageSentHandler&)            = delete;
        CNmMessageSentHandler(CNmMessageSentHandler&&)                 = delete;
        CNmMessageSentHandler& operator=(const CNmMessageSentHandler&) = delete;
        CNmMessageSentHandler& operator=(CNmMessageSentHandler&&)      = delete;
        /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
        void onNotified(const CNmMessageData&) override;

    private:
        CNmPnStateMachine& m_sm;
    };

public:
    CNmPnStateMachine(const CNmPartialStateMachineConfig&, const ara::core::Vector<std::shared_ptr<CNmMessage>>&);
    ~CNmPnStateMachine() override;
    // rule of five
    CNmPnStateMachine()                                    = delete;
    CNmPnStateMachine(const CNmPnStateMachine&)            = delete;
    CNmPnStateMachine(CNmPnStateMachine&&)                 = delete;
    CNmPnStateMachine& operator=(const CNmPnStateMachine&) = delete;
    CNmPnStateMachine& operator=(CNmPnStateMachine&&)      = delete;

    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    void registerRequestedStateUpdateCallback(const std::function<void(bool)>&);
    void unregisterRequestedStateUpdateCallback();

    // implement of CNmStateMachine interface
    void initialize() override;
    void terminate() override;
    ENmStateType getCurrentState() override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void setRequestedState(ENmStateType) override;
    ENmStateType updateState() override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void onNmMessageReceived(const CNmMessageData&) override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void onNmMessageSent(const CNmMessageData&) override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void getLocalNodeIdentifier(ara::core::Vector<uint8_t>&) override;
    /* RULECHECKER_comment(2, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void addNmMessageReceivedHandler(const std::function<void(const CNmMessageData&)>&) override;
    void removeNmMessageReceivedHandler() override;
};
} // namespace nm

#endif
