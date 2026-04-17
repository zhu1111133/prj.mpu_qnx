#include "nissanstatemanager.hpp"
// #include "message_Nissan.hpp"
#include <memory>
#include "otaclientpath.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

NissanStateMachine::NissanStateMachine(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "NissanStateMgr"}
    , m_paraRef{paraRef}
    , m_pkgMgr{std::make_shared<PkgMgr>(m_paraRef)}
{
    Log_Debug(m_paraRef.log) << "create NissanStateMachine";

    registerEventCallback(MsgId::kNissanFotaSession, std::bind(&NissanStateMachine::FotaSessionRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanBackToIdle, std::bind(&NissanStateMachine::BackToIdleRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanCancelRequest, std::bind(&NissanStateMachine::CancelRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanInstallationComplete, std::bind(&NissanStateMachine::InstallationCompleteRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanActivationComplete, std::bind(&NissanStateMachine::ActivationCompleteRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanChangeToCopyingInProgress, std::bind(&NissanStateMachine::ChangeToCopyingInProgressRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanSwitchRequest, std::bind(&NissanStateMachine::SwitchRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanRebootRequest, std::bind(&NissanStateMachine::RebootRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanDiagReprogrammingRequest, std::bind(&NissanStateMachine::DiagReprogrammingRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanRollbackRequest, std::bind(&NissanStateMachine::RollbackRequest, this, std::placeholders::_1));

    registerEventCallback(MsgId::kNissanGetState, std::bind(&NissanStateMachine::GetNissanState, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanDetectFailed, std::bind(&NissanStateMachine::DetectFailedRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kNissanCopyComplete, std::bind(&NissanStateMachine::CopyCompleteRequest, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagVehicleStatusCheck, std::bind(&NissanStateMachine::GetVehicleStatusRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagUpgradeStart, std::bind(&NissanStateMachine::UpgradeStartRes, this, std::placeholders::_1));
}

void NissanStateMachine::start()
{
    initStateTables();
    EventService::start();

    String stringState = OtaPersistence::getNissanStateFlag(m_paraRef.persistence, "kIdle");
    m_currentState = stringToState(stringState);
    m_isResetFromDiagTool = OtaPersistence::getResetFromDiagToolFlag(m_paraRef.persistence, false);
    m_isStartupMgrUpdate = OtaPersistence::getStartupMgrUpdateFlag(m_paraRef.persistence, false);
    m_cancelCounter = OtaPersistence::getCancelCounter(m_paraRef.persistence, 0);

    if(m_currentState == NissanState::kSwitchInProgress){
        if (m_isResetFromDiagTool == false) {
            if (m_isStartupMgrUpdate == false) {
                handleEvent(NissanEvent::kPowerOnResetAndStartupMgrNotUpdate);
            } else {
                handleEvent(NissanEvent::kPowerOnResetAndStartupMgrUpdate);
            }
        }
    }

    if(m_currentState == NissanState::kRebootInProgress){
        if((m_isStartupMgrUpdate == true) || (m_isResetFromDiagTool == false)){
            handleEvent(NissanEvent::kStartupNewBank);
        }
    }

    // Customer requirement: power-on state recovery
    if(m_currentState == NissanState::kActivationComplete){
        handleEvent(NissanEvent::kBackToIdleRequest);
    }
    if(m_currentState == NissanState::kSwitchInProgress || m_currentState == NissanState::kRebootInProgress){
        // Fallback: if flag-based conditions above did not resolve the state, force to kComponentVersionCheckInProgress
        Log_Info(m_paraRef.log) << "Customer power-on fallback: " << stateToString(m_currentState) << " -> kComponentVersionCheckInProgress";
        m_currentState = NissanState::kComponentVersionCheckInProgress;
        OtaPersistence::setNissanStateFlag(m_paraRef.persistence, stateToString(m_currentState));
        componentVersionCheckHandler();
    }

    Log_Debug(m_paraRef.log) << "start NissanStateMachine";
}

void NissanStateMachine::stop()
{
    m_vehicleMonitorRunning = false;
    m_monitorRunning = false;
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop NissanStateMachine";
}

void NissanStateMachine::initStateTables()
{
    std::vector<NissanState> stateBeforeSwitch = {NissanState::kInstallationInProgress, 
                                                  NissanState::kCopyingInProgress, 
                                                  NissanState::kVehicleConditionCheckInProgress, 
                                                  NissanState::kReadyForActivation};
    std::vector<NissanState> stateBehindSwitch = {NissanState::kSwitchInProgress,
                                                  NissanState::kRebootInProgress,
                                                  NissanState::kComponentVersionCheckInProgress,
                                                  NissanState::kConfigurationInstallInProgress,
                                                  NissanState::kRollBackInProgress};
    std::vector<NissanState> stateComplete = {NissanState::kRollbackComplete, NissanState::kActivationComplete};
    std::vector<NissanState> allState = {NissanState::kIdle,
                                         NissanState::kInstallationInProgress,
                                         NissanState::kCopyingInProgress,
                                         NissanState::kVehicleConditionCheckInProgress,
                                         NissanState::kReadyForActivation,
                                         NissanState::kSwitchInProgress,
                                         NissanState::kRebootInProgress,
                                         NissanState::kComponentVersionCheckInProgress,
                                         NissanState::kConfigurationInstallInProgress,
                                         NissanState::kActivationComplete,
                                         NissanState::kErrorDetected,
                                         NissanState::kUpdateErrorDetected,
                                         NissanState::kRollBackInProgress,
                                         NissanState::kRollbackComplete,};

    m_transitionTable = {
        {{{NissanState::kIdle}, NissanEvent::kFotaSessionRequest}, NissanState::kInstallationInProgress},
        {{{NissanState::kIdle}, NissanEvent::kChangeToCopyingInProgress}, NissanState::kCopyingInProgress}, // only config
        {{{NissanState::kInstallationInProgress}, NissanEvent::kInstallationComplete}, NissanState::kCopyingInProgress},
        {{{NissanState::kCopyingInProgress}, NissanEvent::kCopyComplete}, NissanState::kVehicleConditionCheckInProgress},
        {{{NissanState::kVehicleConditionCheckInProgress}, NissanEvent::kVehicleConditionMet}, NissanState::kReadyForActivation},
        {{{NissanState::kReadyForActivation}, NissanEvent::kVehicleConditionNotMet}, NissanState::kVehicleConditionCheckInProgress},
        {{{NissanState::kReadyForActivation}, NissanEvent::kSwitchRequest}, NissanState::kSwitchInProgress},
        {{{NissanState::kSwitchInProgress}, NissanEvent::kRebootRequest}, NissanState::kRebootInProgress},
        {{{NissanState::kSwitchInProgress}, NissanEvent::kPowerOnResetAndStartupMgrNotUpdate}, NissanState::kReadyForActivation},
        {{{NissanState::kSwitchInProgress}, NissanEvent::kPowerOnResetAndStartupMgrUpdate}, NissanState::kComponentVersionCheckInProgress},
        {{{NissanState::kSwitchInProgress,
           NissanState::kComponentVersionCheckInProgress}, NissanEvent::kActivationCompleted}, NissanState::kActivationComplete},
          {{{NissanState::kRebootInProgress}, NissanEvent::kStartupNewBank}, NissanState::kComponentVersionCheckInProgress}, // No configuration install step; check component versions directly.

        /* back to idle */
          {make_pair(allState, NissanEvent::kDiagnosticReprogrammingRequest), NissanState::kIdle}, // This should include all states except kIdle.
        {make_pair(stateBeforeSwitch, NissanEvent::kCancelRequest), NissanState::kIdle},
        {{{NissanState::kErrorDetected}, NissanEvent::kCancelRequest}, NissanState::kIdle},
        {{{NissanState::kActivationComplete,
           NissanState::kUpdateErrorDetected,
           NissanState::kRollbackComplete}, NissanEvent::kBackToIdleRequest}, NissanState::kIdle},
        
        /* Switch to ErrorDetected */
        {make_pair(stateBeforeSwitch, NissanEvent::kDetectFailed), NissanState::kErrorDetected},
        // {{{NissanState::kInstallationInProgress}, NissanEvent::}, NissanState::kErrorDetected}, // TBD.
        
        /* Switch to UpdateErrorDetected */
        {make_pair(stateBehindSwitch, NissanEvent::kCancelRequest), NissanState::kUpdateErrorDetected},
        {make_pair(stateBehindSwitch, NissanEvent::kDetectFailed), NissanState::kUpdateErrorDetected},
        {make_pair(stateBehindSwitch, NissanEvent::kVehicleConditionNotMet), NissanState::kUpdateErrorDetected},
        {make_pair(stateComplete, NissanEvent::kCancelRequest), NissanState::kUpdateErrorDetected},
        {make_pair(stateComplete, NissanEvent::kDetectFailed), NissanState::kUpdateErrorDetected},

        /* Switch to RollBackInProgress */
        {{{NissanState::kVehicleConditionCheckInProgress,
           NissanState::kReadyForActivation,
           NissanState::kSwitchInProgress,
           NissanState::kComponentVersionCheckInProgress,
           NissanState::kConfigurationInstallInProgress,
           NissanState::kActivationComplete}, NissanEvent::kRollbackRequest}, NissanState::kRollBackInProgress},
        
        /* Switch to RollbackComplete */
        {{{NissanState::kRollBackInProgress}, NissanEvent::kPowerOnReset}, NissanState::kRollbackComplete}, // Send reboot response before restart (51 01), then switch state after reboot.
        // {{{NissanState::kRebootInProgress}, NissanEvent::}, NissanState::kRollbackComplete}, // TBD.
    };

    m_guardTable = {
        {{{NissanState::kReadyForActivation}, NissanEvent::kSwitchRequest}, std::bind(&NissanStateMachine::checkVehicleConditionCached, this)},
        // Note: kStartupNewBank and kPowerOnResetAndStartupMgrUpdate are startup-only events;
        // vehicle condition has not been checked yet at boot, so they must NOT be guarded.
        {{{NissanState::kSwitchInProgress,
           NissanState::kComponentVersionCheckInProgress}, NissanEvent::kActivationCompleted}, std::bind(&NissanStateMachine::checkVehicleConditionCached, this)},
          {{{NissanState::kSwitchInProgress}, NissanEvent::kRebootRequest}, std::bind(&NissanStateMachine::checkVehicleConditionCached, this)},

        {make_pair(stateBeforeSwitch, NissanEvent::kCancelRequest), std::bind(&NissanStateMachine::checkCancelCounter, this)},
        {{{NissanState::kErrorDetected}, NissanEvent::kCancelRequest}, std::bind(&NissanStateMachine::checkCancelCounter, this)},

        // UpdateErrorDetected
        {make_pair(stateBehindSwitch, NissanEvent::kCancelRequest), std::bind(&NissanStateMachine::checkCancelCounter, this)},
        {make_pair(stateComplete, NissanEvent::kCancelRequest), std::bind(&NissanStateMachine::checkCancelCounter, this)},
        
        {{{NissanState::kVehicleConditionCheckInProgress,
           NissanState::kReadyForActivation,
           NissanState::kSwitchInProgress,
           NissanState::kComponentVersionCheckInProgress,
           NissanState::kConfigurationInstallInProgress,
           NissanState::kActivationComplete}, NissanEvent::kRollbackRequest}, std::bind(&NissanStateMachine::checkVehicleConditionCached, this)},
    };

    m_actionTable = {
        {NissanState::kIdle, std::bind(&NissanStateMachine::idleHandler, this)},
        {NissanState::kInstallationInProgress, std::bind(&NissanStateMachine::installationInProgressHandler, this)},
        {NissanState::kCopyingInProgress, std::bind(&NissanStateMachine::copyingInProgressHandler, this)},
        {NissanState::kVehicleConditionCheckInProgress, std::bind(&NissanStateMachine::vehicleConditionCheckHandler, this)},
        {NissanState::kReadyForActivation, std::bind(&NissanStateMachine::readyForActivationHandler, this)},
        {NissanState::kSwitchInProgress, std::bind(&NissanStateMachine::switchInProgressHandler, this)},
        {NissanState::kRebootInProgress, std::bind(&NissanStateMachine::rebootInProgressHandler, this)},
        {NissanState::kComponentVersionCheckInProgress, std::bind(&NissanStateMachine::componentVersionCheckHandler, this)},
        {NissanState::kConfigurationInstallInProgress, std::bind(&NissanStateMachine::configurationInstallInProgressHandler, this)},
        {NissanState::kActivationComplete, std::bind(&NissanStateMachine::activationCompleteHandler, this)},
        {NissanState::kErrorDetected, std::bind(&NissanStateMachine::errorDetectedHandler, this)},
        {NissanState::kUpdateErrorDetected, std::bind(&NissanStateMachine::updateErrorDetectedHandler, this)},
        {NissanState::kRollBackInProgress, std::bind(&NissanStateMachine::rollBackInProgressHandler, this)},
        {NissanState::kRollbackComplete, std::bind(&NissanStateMachine::rollbackCompletHandler, this)}
    };
}

bool NissanStateMachine::handleEvent(NissanEvent event)
{
    std::unique_lock<std::mutex> lock(m_queueMutex);
    
    // If an event is being processed, add the new event to the queue and return immediately
    if (m_isProcessing) {
        m_eventQueue.push(event);
        Log_Error(m_paraRef.log) << "event:" << eventToString(event) << "has been added to queue, waiting for processing.";
        return true; // Returning true indicates that the event has been received
    }
    
    m_isProcessing = true; // Mark the start of event processing

    lock.unlock();
    
    // Handle the current event
    bool result = processEventInternal(event);
    
    // Handle other events in the queue
    processQueuedEvents();
    
    return result;
}

void NissanStateMachine::processQueuedEvents() {
    while (true) {
        NissanEvent nextEvent = NissanEvent::kUnkown;
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (m_eventQueue.empty()) {
                m_isProcessing = false;
                break;
            }
            nextEvent = m_eventQueue.front();
            m_eventQueue.pop();
        }

        processEventInternal(nextEvent);
    }
}

bool NissanStateMachine::processEventInternal(NissanEvent event)
{
    NissanState oldState = m_currentState;
    bool transitionFound = false;
    NissanState newState = m_currentState;
 
    // Traverse the m_transitionTable to find matching rules
    for (const auto& entry : m_transitionTable)
    {
        const auto& transitionKey = entry.first; // std::pair<std::vector<NissanState>, NissanEvent>
        const auto& validStates = transitionKey.first; // std::vector<NissanState>
        NissanEvent triggerEvent = transitionKey.second; // Trigger event
        NissanState targetState = entry.second; // Target state
        
        // Check whether the event matches and whether the current state is in the list of allowed source states
        if (triggerEvent == event) {
            // Search for the current state in validStates
            if (std::find(validStates.begin(), validStates.end(), m_currentState) != validStates.end()) {
                transitionFound = true;
                newState = targetState;
                
                // The matching transfer rule has been found. First, check the guard conditions
                auto guardIt = m_guardTable.find(transitionKey);
                if (guardIt != m_guardTable.end()) {
                    bool guardResult = guardIt->second();
                    if (!guardResult) {
                        Log_Error(m_paraRef.log) << "The guard conditions are not met. Trigger event: " << eventToString(event) << " has been stopped. current state: " << stateToString(m_currentState);
                        return false;
                    }
                }
                
                // Perform the corresponding action
                auto actionIt = m_actionTable.find(newState);
                if (actionIt == m_actionTable.end()) {
                    Log_Error(m_paraRef.log) << "Action not found for state: " << stateToString(newState);
                    return false;
                }

                Log_Info(m_paraRef.log) << "Current state:" << stateToString(m_currentState) << ", Target state:" << stateToString(newState) << ", Trigger event:" << eventToString(event);
                m_currentState = newState;
                OtaPersistence::setNissanStateFlag(m_paraRef.persistence, stateToString(m_currentState));
                actionIt->second(); // TODO: Consider whether action handlers need a return value so transition failures can be propagated.
                
                break; // Exit the loop once the first matching rule is found
            }
        }
    }
    
    if (!transitionFound) {
        Log_Error(m_paraRef.log) << "Invalid state transition:" << stateToString(m_currentState) << " -> " << eventToString(event);
        return false;
    }
    
    // update state
    m_currentState = newState;
    // Log_Info(m_paraRef.log) << "state transition success: " << stateToString(oldState) << " -> " << stateToString(m_currentState) << " [事件: " << eventToString(event) << "]";
    Log_Info(m_paraRef.log) << "state transition success: " << stateToString(oldState) << " -> " << stateToString(m_currentState) << " [Event: " << eventToString(event) << "]";
    
    return true;
}

void NissanStateMachine::FotaSessionRequest(Message& msg)
{
    const NissanFotaSessionReq* const msgReq = dynamic_cast<NissanFotaSessionReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan Fota Session Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanFotaSessionRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan Fota Session Request";
    NissanEvent newEvent = NissanEvent::kFotaSessionRequest;
    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "Fota Session Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanFotaSessionRes>(true)); // TODO: The final result should come from the handler to avoid queue-accept success but execution failure.
    } else {
        Log_Error(m_paraRef.log) << "Fota Session Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanFotaSessionRes>(false));
    }
}

void NissanStateMachine::BackToIdleRequest(Message& msg)
{
    const NissanBackToIdleReq* const msgReq = dynamic_cast<NissanBackToIdleReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan back to idle Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanBackToIdleRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan back to idle request";
    NissanEvent newEvent = NissanEvent::kBackToIdleRequest;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "back to idle Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanBackToIdleRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "back to idle Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanBackToIdleRes>(false));
    }
}

void NissanStateMachine::CancelRequest(Message& msg)
{
    const NissanCancelRequestReq* const msgReq = dynamic_cast<NissanCancelRequestReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan cancel Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanCancelRequestRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan cancel request";
    NissanEvent newEvent = NissanEvent::kCancelRequest;
    m_cancelCounter++;
    OtaPersistence::setCancelCounter(m_paraRef.persistence, m_cancelCounter);

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "cancel Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanCancelRequestRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "cancel Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanCancelRequestRes>(false));
    }
}

void NissanStateMachine::InstallationCompleteRequest(Message& msg)
{
    const NissanInstallationCompleteReq* const msgReq = dynamic_cast<NissanInstallationCompleteReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan installation complete Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanInstallationCompleteRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan installation complete request";
    NissanEvent newEvent = NissanEvent::kInstallationComplete;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "installation complete Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanInstallationCompleteRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "installation complete Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanInstallationCompleteRes>(false));
    }
}

void NissanStateMachine::ActivationCompleteRequest(Message& msg)
{
    const NissanActivationCompleteReq* const msgReq = dynamic_cast<NissanActivationCompleteReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan activation complete Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanActivationCompleteRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan activation complete request";
    NissanEvent newEvent = NissanEvent::kActivationCompleted;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "activation complete Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanActivationCompleteRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "activation complete Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanActivationCompleteRes>(false));
    }
}

void NissanStateMachine::ChangeToCopyingInProgressRequest(Message& msg)
{
    const NissanChangeToCopyingInProgressReq* const msgReq = dynamic_cast<NissanChangeToCopyingInProgressReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan change to copying in progress Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanChangeToCopyingInProgressRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan change to copying in progress request";
    NissanEvent newEvent = NissanEvent::kChangeToCopyingInProgress;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "change to copying in progress Request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanChangeToCopyingInProgressRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "change to copying in progress Request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanChangeToCopyingInProgressRes>(false));
    }
}

void NissanStateMachine::SwitchRequest(Message& msg)
{
    const NissanSwitchRequestReq* const msgReq = dynamic_cast<NissanSwitchRequestReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan switch Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanSwitchRequestRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan switch request";
    NissanEvent newEvent = NissanEvent::kSwitchRequest;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "switch request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanSwitchRequestRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "switch request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanSwitchRequestRes>(false));
    }
}

void NissanStateMachine::RebootRequest(Message& msg)
{
    const NissanRebootRequestReq* const msgReq = dynamic_cast<NissanRebootRequestReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan reboot Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanRebootRequestRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan reboot request";
    NissanEvent newEvent = NissanEvent::kRebootRequest;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "reboot request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanRebootRequestRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "reboot request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanRebootRequestRes>(false));
    }
}

void NissanStateMachine::DiagReprogrammingRequest(Message& msg)
{
    const NissanDiagReprogrammingReq* const msgReq = dynamic_cast<NissanDiagReprogrammingReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan diag reprogramming Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanDiagReprogrammingRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan diag reprogramming request";

    // High-priority force-idle request: drop stale queued events from previous OTA flow.
    {
        std::lock_guard<std::mutex> lock(m_queueMutex);
        std::queue<NissanEvent> emptyQueue;
        std::swap(m_eventQueue, emptyQueue);
    }

    NissanEvent newEvent = NissanEvent::kDiagnosticReprogrammingRequest;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "diag reprogramming request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanDiagReprogrammingRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "diag reprogramming request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanDiagReprogrammingRes>(false));
    }
}

void NissanStateMachine::RollbackRequest(Message& msg)
{
    const NissanRollbackRequestReq* const msgReq = dynamic_cast<NissanRollbackRequestReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan rollback Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanRollbackRequestRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan rollback request";
    NissanEvent newEvent = NissanEvent::kRollbackRequest;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "rollback request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanDiagReprogrammingRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "rollback request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDiagProvider*/, std::make_unique<NissanDiagReprogrammingRes>(false));
    }
}

void NissanStateMachine::GetNissanState(Message& msg)
{
    const GetNissanStateReq* const msgReq = dynamic_cast<GetNissanStateReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Get Nissan State message";
        return;
    }

    NissanState currentState = m_currentState;
    m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<GetNissanStateRes>(currentState));
}

void NissanStateMachine::DetectFailedRequest(Message& msg)
{
    const NissanDetectFailedReq* const msgReq = dynamic_cast<NissanDetectFailedReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not Nissan detect failed Request message";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<NissanDetectFailedRes>(false));
        return;
    }
    Log_Info(m_paraRef.log) << "recv Nissan detect failed request";
    NissanEvent newEvent = NissanEvent::kDetectFailed;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "detect failed request transition state success.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<NissanDetectFailedRes>(true));
    } else {
        Log_Error(m_paraRef.log) << "detect failed request transition state failed.";
        m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<NissanDetectFailedRes>(false));
    }
}

void NissanStateMachine::CopyCompleteRequest(Message& msg)
{
    Log_Info(m_paraRef.log) << "recv Nissan copy complete request";
    NissanEvent newEvent = NissanEvent::kCopyComplete;

    if (true == handleEvent(newEvent)) {
        Log_Info(m_paraRef.log) << "copy complete request transition state success.";
    } else {
        Log_Error(m_paraRef.log) << "copy complete request transition state failed.";
    }
}

void NissanStateMachine::idleHandler()
{
    Log_Info(m_paraRef.log) << "state change to kIdle.";
    if (m_pkgMgr != nullptr) {
        m_pkgMgr->cleanup();
    }
    
    std::unique_ptr<FuncClearDTCReq> msgPtr = std::make_unique<FuncClearDTCReq>();
    m_event.sendEvent(EventId::EventDiagRequester, std::move(msgPtr));

    // TODO: how to clear signature?

    
}

void NissanStateMachine::installationInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kInstallationInProgress.";

}

void NissanStateMachine::copyingInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kCopyingInProgress.";
    // Stay here; kCopyComplete will be triggered by PF via diagFOTAStatusChangeCallback
}

void NissanStateMachine::vehicleConditionCheckHandler()
{
    Log_Info(m_paraRef.log) << "state change to kVehicleConditionCheckInProgress.";
    // Start cyclic vehicle condition check; when condition met → kReadyForActivation
    startVehicleConditionMonitor();
}

void NissanStateMachine::readyForActivationHandler()
{
    Log_Info(m_paraRef.log) << "state change to kReadyForActivation.";
    // Continue cyclic monitoring: when vehicle condition degrades → back to kVehicleConditionCheckInProgress
    startVehicleConditionMonitor();
}

void NissanStateMachine::startVehicleConditionMonitor()
{
    // Stop any existing monitor before starting a new one
    if (m_vehicleMonitorRunning) {
        m_vehicleMonitorRunning = false;
        // Brief wait for old thread to notice the flag
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    m_vehicleMonitorRunning = true;
    m_monitorGeneration++;
    m_vehicleMonitorThread = std::thread(&NissanStateMachine::vehicleConditionMonitorThread, this);
    m_vehicleMonitorThread.detach();
}

void NissanStateMachine::vehicleConditionMonitorThread()
{
    Log_Info(m_paraRef.log) << "Vehicle condition monitor thread started.";
    const int myGeneration = m_monitorGeneration.load();
    while (m_vehicleMonitorRunning) {
        NissanState currentState = m_currentState;

        // Run in all states that need vehicle condition monitoring
        if (currentState != NissanState::kVehicleConditionCheckInProgress &&
            currentState != NissanState::kReadyForActivation &&
            currentState != NissanState::kSwitchInProgress &&
            currentState != NissanState::kRebootInProgress &&
            currentState != NissanState::kComponentVersionCheckInProgress) {
            break;
        }

        bool conditionMet = checkVehicleCondition();
        m_vehicleConditionMet = conditionMet;

        if (currentState == NissanState::kVehicleConditionCheckInProgress && conditionMet) {
            Log_Info(m_paraRef.log) << "Vehicle condition met, transitioning to kReadyForActivation.";
            handleEvent(NissanEvent::kVehicleConditionMet);
            // Notify DiagProvider of the state change
            m_event.sendEvent(EventId::EventDiagProvider, std::make_unique<GetNissanStateRes>(m_currentState));
            // readyForActivationHandler will start a new monitor thread, so exit this one
            break;
        }

        if (currentState == NissanState::kReadyForActivation && !conditionMet) {
            Log_Info(m_paraRef.log) << "Vehicle condition degraded in kReadyForActivation, transitioning back.";
            handleEvent(NissanEvent::kVehicleConditionNotMet);
            // Notify DiagProvider of the state change
            m_event.sendEvent(EventId::EventDiagProvider, std::make_unique<GetNissanStateRes>(m_currentState));
            // vehicleConditionCheckHandler will start a new monitor thread, so exit this one
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    // Only clear the flag if no new monitor was started (avoid killing the replacement thread)
    if (m_monitorGeneration.load() == myGeneration) {
        m_vehicleMonitorRunning = false;
    }
    Log_Info(m_paraRef.log) << "Vehicle condition monitor thread stopped.";
}

void NissanStateMachine::switchInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kSwitchInProgress.";
    // Continue cyclic vehicle condition monitoring for guards
    startVehicleConditionMonitor();

    setInstallStatusCallback([=](DiagGetResultInd::DiagGetResultDef status, int progress) {
        std::cout << "Status: " << static_cast<int>(status) << ", Progress: " << progress << "%" << std::endl;
        
        if (status == DiagGetResultInd::DiagGetResultDef::kInstallSucceed) {
            m_isStartupMgrUpdate = true;
            OtaPersistence::setStartupMgrUpdateFlag(m_paraRef.persistence, true);

            // TODO: need to change boot chain?

        } else if ((status == DiagGetResultInd::DiagGetResultDef::kOtherFailures) || 
                   (status == DiagGetResultInd::DiagGetResultDef::kVerifyFailed) ||
                   (status == DiagGetResultInd::DiagGetResultDef::kInstallFailed)) {
            handleEvent(NissanEvent::kDetectFailed);
        }
    });

    if (false == UpgradeStart()) {
        Log_Error(m_paraRef.log) << "upgrade start failed!";
        handleEvent(NissanEvent::kDetectFailed);
    }

    // TODO: Continuously monitor installation result.
    m_installStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    m_installProgress = 0;
    startInstallationMonitor();
}

bool NissanStateMachine::UpgradeStart()
{
    // TODO: upgrade start and get result
    Promise<InstallStartOutput> p;
    Future<InstallStartOutput> f = p.get_future();

    auto msgPtr = std::make_unique<DiagUpgradeStartReq>(true, true, false, true, true, ota_paths::SW_PACKAGE_PATH);
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(std::chrono::seconds(5)) == result_type::timeout) {
        Log_Error(m_paraRef.log) << "UpgradeStart timeout";
        return false;
    }

    InstallStartOutput outData = f.get();
    if (outData.m_indicates == InstallStartOutput::IndicatesType::Successful) {
        return true;
    } else {
        return false;
    }
}

void NissanStateMachine::UpgradeStartRes(Message& msg)
{
    // Installation has just started; consider updating m_installStatus here.

    InstallStartOutput out{InstallStartOutput::IndicatesType::Successful};

    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<InstallStartOutput, ara::core::ErrorCode>>(pr);
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    } else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void NissanStateMachine::startInstallationMonitor()
{
    if (m_monitorRunning) {
        Log_Warn(m_paraRef.log) << "Installation monitor is already running.";
        return;
    }
    
    m_monitorRunning = true;
    m_installMonitorThread = std::thread(&NissanStateMachine::installationMonitorThread, this);
    m_installMonitorThread.detach();
}

void NissanStateMachine::installationMonitorThread()
{
    Log_Info(m_paraRef.log) << "Installation monitor thread started.";
    
    DiagGetResultInd::DiagGetResultDef lastStatus = DiagGetResultInd::DiagGetResultDef::kInstalling;
    
    while (m_monitorRunning)
    {
        int currentProgress = m_installProgress.load();
        DiagGetResultInd::DiagGetResultDef currentStatus = m_installStatus.load();
        
        // Check status changes.
        if (currentStatus != lastStatus)
        {
            Log_Info(m_paraRef.log) << "Installation status changed: " 
                                   << static_cast<int>(lastStatus) << " -> " 
                                   << static_cast<int>(currentStatus)
                                   << ", Progress: " << currentProgress << "%";
            
            // Notify main flow about the status change.
            notifyStatusChange(currentStatus, currentProgress);
            
            // Exit monitor loop when installation is finished (success or failure).
            if (currentStatus != DiagGetResultInd::DiagGetResultDef::kInstalling) {
                break;
            }
            
            lastStatus = currentStatus;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    
    m_monitorRunning = false;
    Log_Info(m_paraRef.log) << "Installation monitor thread stopped.";
}

void NissanStateMachine::notifyStatusChange(DiagGetResultInd::DiagGetResultDef status, int progress)
{
    if (m_statusCallback) {
        m_statusCallback(status, progress);
    }
}

void NissanStateMachine::setInstallStatusCallback(StatusCallback callback) {
    m_statusCallback = callback;
}

void NissanStateMachine::rebootInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kRebootInProgress.";
    // Continue cyclic vehicle condition monitoring for guards
    startVehicleConditionMonitor();
}

void NissanStateMachine::componentVersionCheckHandler()
{
    Log_Info(m_paraRef.log) << "state change to kComponentVersionCheckInProgress.";
    // Continue cyclic vehicle condition monitoring for guards
    startVehicleConditionMonitor();
}

void NissanStateMachine::configurationInstallInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kConfigurationInstallInProgress.";

}

void NissanStateMachine::activationCompleteHandler()
{
    Log_Info(m_paraRef.log) << "state change to kActivationComplete.";
    m_cancelCounter = 0;
}

void NissanStateMachine::errorDetectedHandler()
{
    Log_Info(m_paraRef.log) << "state change to kErrorDetected.";

    if (m_pkgMgr != nullptr) {
        m_pkgMgr->cleanup();
    }
    
    std::unique_ptr<FuncClearDTCReq> msgPtr = std::make_unique<FuncClearDTCReq>();
    m_event.sendEvent(EventId::EventDiagRequester, std::move(msgPtr));

    // TODO: how to clear signature?
}

void NissanStateMachine::updateErrorDetectedHandler()
{
    Log_Info(m_paraRef.log) << "state change to kUpdateErrorDetected.";

}

void NissanStateMachine::rollBackInProgressHandler()
{
    Log_Info(m_paraRef.log) << "state change to kRollBackInProgress.";

    // Trigger rollback request.
}

void NissanStateMachine::rollbackCompletHandler()
{
    Log_Info(m_paraRef.log) << "state change to kRollbackComplete.";
    m_cancelCounter = 0;
}

bool NissanStateMachine::checkVehicleConditionCached()
{
    // Used by guards called from message handler thread (e.g. kSwitchRequest).
    // Cannot use checkVehicleCondition() here because it sends a request and waits
    // for a response on the same event loop thread → deadlock.
    // Instead, return the last result from the cyclic monitor thread.
    bool cached = m_vehicleConditionMet.load();
    if (cached) {
        Log_Info(m_paraRef.log) << "Vehicle Condition Check Passed (cached)";
    } else {
        Log_Error(m_paraRef.log) << "Vehicle Condition Check Failed (cached)";
    }
    return cached;
}

bool NissanStateMachine::checkVehicleCondition()
{
    Promise<VehicleConditionCheckOutput> p;
    Future<VehicleConditionCheckOutput> f = p.get_future();

    auto msgPtr = std::make_unique<DiagGetVehicleStatusReq>();
    const SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    if (f.wait_for(std::chrono::seconds(5)) == result_type::timeout) {
        Log_Error(m_paraRef.log) << "GetVehicleStatus timeout";
        return false;
    }

    VehicleConditionCheckOutput outData = f.get();
    if (outData.m_result == true) {
        return true;
    } else {
        return false;
    }
}

void NissanStateMachine::GetVehicleStatusRes(Message& msg)
{
    VehicleConditionCheckOutput out;

    if (msg.isError()) {
        Log_Error(m_paraRef.log) << "vehicleStatusCheckRes error: " << msg.getErrCode();
        out.m_result = false;
    } else {
        const DiagGetVehicleStatusRes* const diagRes = dynamic_cast<DiagGetVehicleStatusRes*>(&msg);
        if (diagRes == nullptr) {
            Log_Warn(m_paraRef.log) << "not DiagGetVehicleStatusRes msg";
            out.m_result = false;
        } else {
            out.m_result = diagRes->getVehicleStatus();
            if (out.m_result) {
                Log_Info(m_paraRef.log) << "Vehicle Condition Check Passed";
            } else {
                Log_Error(m_paraRef.log) << "Vehicle Condition Check Failed";
            }
        }
    }

    auto pr = safeMapAt(msg.getSeqId());
    auto* p = &ara::core::get<ara::core::Promise<VehicleConditionCheckOutput, ara::core::ErrorCode>>(pr);   
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    } else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

bool NissanStateMachine::checkCancelCounter()
{
    if (m_cancelCounter >= maxCancelCounter) {
        return false;
    } else {
        return true;
    }
}

NissanState NissanStateMachine::stringToState(String stateStr)
{
    if (stateStr == "kIdle") return NissanState::kIdle;
    if (stateStr == "kInstallationInProgress") return NissanState::kInstallationInProgress;
    if (stateStr == "kCopyingInProgress") return NissanState::kCopyingInProgress;
    if (stateStr == "kVehicleConditionCheckInProgress") return NissanState::kVehicleConditionCheckInProgress;
    if (stateStr == "kReadyForActivation") return NissanState::kReadyForActivation;
    if (stateStr == "kSwitchInProgress") return NissanState::kSwitchInProgress;
    if (stateStr == "kRebootInProgress") return NissanState::kRebootInProgress;
    if (stateStr == "kComponentVersionCheckInProgress") return NissanState::kComponentVersionCheckInProgress;
    if (stateStr == "kConfigurationInstallInProgress") return NissanState::kConfigurationInstallInProgress;
    if (stateStr == "kActivationComplete") return NissanState::kActivationComplete;
    if (stateStr == "kErrorDetected") return NissanState::kErrorDetected;
    if (stateStr == "kUpdateErrorDetected") return NissanState::kUpdateErrorDetected;
    if (stateStr == "kRollBackInProgress") return NissanState::kRollBackInProgress;
    if (stateStr == "kRollbackComplete") return NissanState::kRollbackComplete;
    return NissanState::kUnkown;
}

std::string NissanStateMachine::stateToString(NissanState state)
{
    switch (state) {
        case NissanState::kIdle: return "kIdle";
        case NissanState::kInstallationInProgress: return "kInstallationInProgress";
        case NissanState::kCopyingInProgress: return "kCopyingInProgress";
        case NissanState::kVehicleConditionCheckInProgress: return "kVehicleConditionCheckInProgress";
        case NissanState::kReadyForActivation: return "kReadyForActivation";
        case NissanState::kSwitchInProgress: return "kSwitchInProgress";
        case NissanState::kRebootInProgress: return "kRebootInProgress";
        case NissanState::kComponentVersionCheckInProgress: return "kComponentVersionCheckInProgress";
        case NissanState::kConfigurationInstallInProgress: return "kConfigurationInstallInProgress";
        case NissanState::kActivationComplete: return "kActivationComplete";
        case NissanState::kErrorDetected: return "kErrorDetected";
        case NissanState::kUpdateErrorDetected: return "kUpdateErrorDetected";
        case NissanState::kRollBackInProgress: return "kRollBackInProgress";
        case NissanState::kRollbackComplete: return "kRollbackComplete";
        default: return "UNKNOWN";
    }
}

NissanEvent NissanStateMachine::stringToEvent(String eventStr)
{
    if (eventStr == "kFotaSessionRequest") return NissanEvent::kFotaSessionRequest;
    if (eventStr == "kBackToIdleRequest") return NissanEvent::kBackToIdleRequest;
    if (eventStr == "kCancelRequest") return NissanEvent::kCancelRequest;
    if (eventStr == "kInstallationComplete") return NissanEvent::kInstallationComplete;
    if (eventStr == "kActivationComplete, ") return NissanEvent::kActivationCompleted;
    if (eventStr == "kChangeToCopyingInProgress") return NissanEvent::kChangeToCopyingInProgress;
    if (eventStr == "kCopyComplete") return NissanEvent::kCopyComplete;
    if (eventStr == "kVehicleConditionMet") return NissanEvent::kVehicleConditionMet;
    if (eventStr == "kVehicleConditionNotMet") return NissanEvent::kVehicleConditionNotMet;
    if (eventStr == "kSwitchRequest") return NissanEvent::kSwitchRequest;
    if (eventStr == "kRebootRequest") return NissanEvent::kRebootRequest;
    if (eventStr == "kPowerOnReset") return NissanEvent::kPowerOnReset;
    if (eventStr == "kPowerOnResetAndStartupMgrNotUpdate") return NissanEvent::kPowerOnResetAndStartupMgrNotUpdate;
    if (eventStr == "kPowerOnResetAndStartupMgrUpdate") return NissanEvent::kPowerOnResetAndStartupMgrUpdate;
    if (eventStr == "kStartupNewBank") return NissanEvent::kStartupNewBank;
    if (eventStr == "kDiagnosticReprogrammingRequest") return NissanEvent::kDiagnosticReprogrammingRequest;
    if (eventStr == "kRollbackRequest") return NissanEvent::kRollbackRequest;
    if (eventStr == "kDetectFailed") return NissanEvent::kDetectFailed;
    return NissanEvent::kUnkown;
}

std::string NissanStateMachine::eventToString(NissanEvent event)
{
    switch (event) {
        case NissanEvent::kFotaSessionRequest: return "kFotaSessionRequest";
        case NissanEvent::kBackToIdleRequest: return "kBackToIdleRequest";
        case NissanEvent::kCancelRequest: return "kCancelRequest";
        case NissanEvent::kInstallationComplete: return "kInstallationComplete";
        case NissanEvent::kActivationCompleted: return "kActivationComplete, ";
        case NissanEvent::kChangeToCopyingInProgress: return "kChangeToCopyingInProgress";
        case NissanEvent::kCopyComplete: return "kCopyComplete";
        case NissanEvent::kVehicleConditionMet: return "kVehicleConditionMet";
        case NissanEvent::kVehicleConditionNotMet: return "kVehicleConditionNotMet";
        case NissanEvent::kSwitchRequest: return "kSwitchRequest";
        case NissanEvent::kRebootRequest: return "kRebootRequest";
        case NissanEvent::kPowerOnReset: return "kPowerOnReset";
        case NissanEvent::kPowerOnResetAndStartupMgrNotUpdate: return "kPowerOnResetAndStartupMgrNotUpdate";
        case NissanEvent::kPowerOnResetAndStartupMgrUpdate: return "kPowerOnResetAndStartupMgrUpdate";
        case NissanEvent::kStartupNewBank: return "kStartupNewBank";
        case NissanEvent::kDiagnosticReprogrammingRequest: return "kDiagnosticReprogrammingRequest";
        case NissanEvent::kRollbackRequest: return "kRollbackRequest";
        case NissanEvent::kDetectFailed: return "kDetectFailed";
        default: return "UNKNOWN";
    }
}

void NissanStateMachine::safeMapEmplace(SeqId seqId, DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}

NissanStateMachine::DoPromiseType&& NissanStateMachine::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}

void NissanStateMachine::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}


}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch