#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "EcuModeMgrInternal.hpp"
#include "evt/message_osm.hpp"

#include "evt/message_sm.hpp" /*PRQA S 1060*/
#include "evt/message_power_manager.hpp"
#include "global_config.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h" 

#ifdef ECU_MODE_HAS_SLAVE
#include "PeerEcuModeRspMsg.h"
#endif

#include "esm/IEcuModeEventNotifier.hpp"
#include "esm/ErrorReporter.hpp"

#include "inc/messages/SysModeReqMsg.h"
#include "inc/messages/SysModeRspMsg.h" /*PRQA S 1060*/
namespace stm
{
namespace ecu
{

EcuModeMgrInternal::EcuModeMgrInternal(
    IEcuModeCustomer &customer,
    uint8_t index,
    msg_loop::EventHelper &event_helper,
    ErrorReporter &error_reporter,
    uint32_t get_mcu_mode_interval_ms,
    uint32_t max_times,
    int32_t heartbeat_interval_ms)
: _customer{customer}
, _index{index}
, _event_helper{event_helper}
, _error_reporter{error_reporter}
, _sys_mode{SysModeType::Reserved}
, _heartbeat_interval_ms{heartbeat_interval_ms}
#ifdef ECU_MODE_HAS_SLAVE
, _peer_ecu_alive_check_requester{
    _event_helper,
    max_times,
    std::chrono::milliseconds(get_mcu_mode_interval_ms),
    std::bind(&ErrorReporter::reportEcuModeSyncFailed, &_error_reporter)}
#endif
{
    LOG_DEBUG;
    std::ignore = get_mcu_mode_interval_ms;
    std::ignore = max_times;

    _event_helper.RegisterEventCallback(
        MsgId::kPmShutdownPrepare,
        std::bind(&EcuModeMgrInternal::handlePrepareShutdown, this, std::placeholders::_1));
}

void EcuModeMgrInternal::triggerHeartbeat() /*PRQA S 4212*/
{
    ipc::SocHeartMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

void EcuModeMgrInternal::ReceiveSysModeFromHost(ecu::SysModeType sys_mode)
{
    LOG_DEBUG;
    _event_helper.PostTask(std::bind(&EcuModeMgrInternal::handleReceiveSysMode, this, sys_mode));
}

void EcuModeMgrInternal::handleReceiveSysMode(ecu::SysModeType sys_mode)
{
    _sys_mode = sys_mode;

    // sys mode received means that the connection is built
    if (not _heartbeat_timer->IsRunning()) {
        std::ignore = _heartbeat_timer->Enable();
    }

    _customer.UpdateRunningSocMode(_sys_mode);

    for (auto& observer : _observers) {
        observer->SysModeChanged(_sys_mode);
    }
}

void EcuModeMgrInternal::Init()
{
    LOG_DEBUG;

    _heartbeat_timer = std::make_unique<RepeatedTimer>(_heartbeat_interval_ms, *this, &EcuModeMgrInternal::triggerHeartbeat); 
    _event_helper.AttachTimer(*_heartbeat_timer);

#ifdef ECU_MODE_HAS_SLAVE
    _peer_ecu_alive_check_requester.Init();
#endif

    _error_reporter.Init();
}

void EcuModeMgrInternal::Run() const
{
#ifdef ECU_MODE_HAS_SLAVE
    _peer_ecu_alive_check_requester.RequestState(std::bind(&EcuModeMgrInternal::request_peerEcuAliveDetection, this));
#endif
}

void EcuModeMgrInternal::Stop() const
{
    LOG_DEBUG;

    _event_helper.DeattachTimer(*_heartbeat_timer);

#ifdef ECU_MODE_HAS_SLAVE
    _peer_ecu_alive_check_requester.DeInit();
#endif
}

void EcuModeMgrInternal::handlePrepareShutdown(Message &msg) const
{
    std::ignore = static_cast<evt::PrepareShutdownMsg&>(msg);    /*PRQA S  3076*/

    // prepare_shutdown received means that mcu is ready to shutdown,
    // heartbeat will not work
    std::ignore = _heartbeat_timer->Disable();
}

EcuModeMgrInternal::~EcuModeMgrInternal()
{
    //LOG_DEBUG;
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

#ifdef ECU_MODE_HAS_SLAVE
void EcuModeMgrInternal::receivePeerEcuMode(uint8_t index, ecu::SysModeType sys_mode)
{
    if (_peer_ecu_alive_check_requester.IsDone()) {
        LOG_WARN << "request already done, why receiving response again? pls check";
        return;
    }

    LOG_DEBUG;

    _peer_ecu_alive_check_requester.Done();

    _error_reporter.reportEcuModeSyncSuccess();

    bool is_soc_mode_same = (_sys_mode == sys_mode) && (_sys_mode != ecu::SysModeType::Reserved);
    for (auto& observer : _observers) {
        observer->SyncResult(is_soc_mode_same, _sys_mode);
    }

    if (is_soc_mode_same) {
        _error_reporter.reportEcuModeMatched();
    } else {
        _error_reporter.reportEcuModeNotMatched();
    }

    _customer.ReceiveIndexedEcuMode(index, sys_mode);
}

void EcuModeMgrInternal::IPC_receivePeerEcuMode(uint8_t index, ecu::SysModeType sys_mode)
{
    LOG_DEBUG;

    _event_helper.PostTask(std::bind(&EcuModeMgrInternal::receivePeerEcuMode, this, index, sys_mode));    /*PRQA S  4126*/
}

void EcuModeMgrInternal::handleRequestEcuMode() const
{
    LOG_DEBUG;

    if (_sys_mode == ecu::SysModeType::Reserved) {
        LOG_ERROR << "sys mode is Reserved, pls check";
        return;
    }

    ipc::ForwardPeerEcuModeRspMsg response{_index, _sys_mode};
    ipc::MessageRouter::getInstance()->SendMessage(response);
}

void EcuModeMgrInternal::IPC_handleRequestEcuMode() const
{
    LOG_DEBUG;
    _event_helper.PostTask(std::bind(&EcuModeMgrInternal::handleRequestEcuMode, this));
}

void EcuModeMgrInternal::request_peerEcuAliveDetection()
{
    ipc::ForwardPeerEcuModeReqMsg msg;
    ipc::MessageRouter::getInstance()->SendMessage(msg);
}

#endif

}  // namespace ecu
}  // namespace stm
