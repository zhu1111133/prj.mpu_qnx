#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <algorithm>
#include <queue>
#include <mutex>
#include <thread>
#include <atomic>
#include <condition_variable>

#include "message_fun.hpp"
#include "message_Nissan.hpp"
#include "message_diag.hpp"

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

// enum class NissanState 
// {
//     kIdle,
//     kInstallationInProgress,
//     kCopyingInProgress,
//     kVehicleConditionCheckInProgress,
//     kReadyForActivation,
//     kSwitchInProgress,
//     kRebootInProgress,
//     kComponentVersionCheckInProgress,
//     kConfigurationInstallInProgress,
//     kActivationComplete,
//     kErrorDetected,
//     kUpdateErrorDetected,
//     kRollBackInProgress,
//     kRollbackComplete
// };

enum class NissanEvent
{
    kFotaSessionRequest, // 10 42
    kBackToIdleRequest, // 31 01 02 A0 00
    kCancelRequest, // 31 01 02 A0 01
    kInstallationComplete, // 31 01 02 A0 02
    kActivationCompleted,   // 31 01 02 A0 03
    kChangeToCopyingInProgress, // 31 01 02 A0 04
    kCopyComplete,
    kVehicleConditionMet,
    kVehicleConditionNotMet,
    kSwitchRequest,
    kRebootRequest,
    kPowerOnReset,
    kPowerOnResetAndStartupMgrNotUpdate,
    kPowerOnResetAndStartupMgrUpdate,
    kStartupNewBank,
    kDiagnosticReprogrammingRequest,
    kRollbackRequest,
    kDetectFailed,
    kUnkown
};

const uint32_t maxCancelCounter = 255;

class NissanStateMachine : public EventService
{
public:
    using Ptr = std::unique_ptr<NissanStateMachine>;
    using StatusCallback = std::function<void(DiagGetResultInd::DiagGetResultDef, int)>;

    using DoPromiseType = Variant<
        Promise<VehicleConditionCheckOutput>,
        Promise<InstallStartOutput>,
        Promise<void>>;  /// using ara::core::Variant

    /// Explicit parameterized constructor
    NissanStateMachine(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    NissanStateMachine(const NissanStateMachine&) = delete;
    /// Move Semantics
    NissanStateMachine(NissanStateMachine&& that) noexcept = delete;
    /// Copy Semantics
    NissanStateMachine& operator=(const NissanStateMachine& that) = delete;
    /// Move Semantics
    NissanStateMachine& operator=(NissanStateMachine&&) = delete;

    void start() override;
    void stop() override;

    /// Virtual destructor
    ~NissanStateMachine() override = default;
    
    NissanState getCurrentState() const {
        return m_currentState;
    }

    // void setCurrentState(NissanState state) {
    //     m_currentState = state;
    // }

    // 工具函数：状态和事件转字符串（保持不变）
    // Utility functions: Convert states and events to strings (while keeping them unchanged).
    std::string stateToString(NissanState state);
    NissanState stringToState(String stateStr);

    std::string eventToString(NissanEvent event);
    NissanEvent stringToEvent(String eventStr);

    bool handleEvent(NissanEvent event);

private:
    void initStateTables();
    void processQueuedEvents();
    bool processEventInternal(NissanEvent event);

    /* guard handler */
    bool checkVehicleCondition();
    bool checkVehicleConditionCached();
    bool checkCancelCounter();

    /* External Event */
    void FotaSessionRequest(Message& msg);
    void BackToIdleRequest(Message& msg);
    void CancelRequest(Message& msg);
    void InstallationCompleteRequest(Message& msg);
    void ActivationCompleteRequest(Message& msg);
    void ChangeToCopyingInProgressRequest(Message& msg);
    void SwitchRequest(Message& msg);
    void RebootRequest(Message& msg);
    void DiagReprogrammingRequest(Message& msg);
    void RollbackRequest(Message& msg);

    void GetNissanState(Message& msg);
    void DetectFailedRequest(Message& msg);
    void CopyCompleteRequest(Message& msg);
    void GetVehicleStatusRes(Message& msg);
    bool UpgradeStart();
    void UpgradeStartRes(Message& msg);

    void startInstallationMonitor();
    void installationMonitorThread();
    void notifyStatusChange(DiagGetResultInd::DiagGetResultDef status, int progress);
    void setInstallStatusCallback(StatusCallback callback);

    void startVehicleConditionMonitor();
    void vehicleConditionMonitorThread();

    /* state handler */
    void idleHandler();
    void installationInProgressHandler();
    void copyingInProgressHandler();
    void vehicleConditionCheckHandler();
    void readyForActivationHandler();
    void switchInProgressHandler();
    void rebootInProgressHandler();
    void componentVersionCheckHandler();
    void configurationInstallInProgressHandler();
    void activationCompleteHandler();
    void errorDetectedHandler();
    void updateErrorDetectedHandler();
    void rollBackInProgressHandler();
    void rollbackCompletHandler();

    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;

    NissanState m_currentState;
    std::map<std::pair<std::vector<NissanState>, NissanEvent>, NissanState> m_transitionTable;
    std::map<std::pair<std::vector<NissanState>, NissanEvent>, std::function<bool()>> m_guardTable;
    std::map<NissanState, std::function<void()>> m_actionTable;

    std::queue<NissanEvent> m_eventQueue;
    std::mutex m_queueMutex;
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};

    uint32_t m_cancelCounter = 0;
    bool m_isProcessing = false;
    bool m_isResetFromDiagTool = false;
    bool m_isStartupMgrUpdate = false;

    std::atomic<int> m_installProgress{0};
    std::atomic<DiagGetResultInd::DiagGetResultDef> m_installStatus{DiagGetResultInd::DiagGetResultDef::kInstalling};
    
    // 线程控制
    // Thread control
    std::thread m_installMonitorThread;
    std::atomic<bool> m_monitorRunning{false};

    std::thread m_vehicleMonitorThread;
    std::atomic<bool> m_vehicleMonitorRunning{false};
    std::atomic<int> m_monitorGeneration{0};
    std::atomic<bool> m_vehicleConditionMet{false};
    std::mutex m_statusMutex;
    std::condition_variable m_statusCV;
    
    // 回调函数类型
    // Callback function type
    StatusCallback m_statusCallback;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch