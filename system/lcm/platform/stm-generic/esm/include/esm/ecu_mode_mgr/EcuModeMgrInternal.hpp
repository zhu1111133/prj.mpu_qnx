#ifndef ESM_INCLUDE_ESM_ECU_MODE_MGR_HPP
#define ESM_INCLUDE_ESM_ECU_MODE_MGR_HPP

#include "EventHelper.hpp"

#include "processconfig.hpp"
#include "ecu_state/EcuState_Enum.hpp"

#include "IEcuModeCustomer.hpp"

#include "RetriedRequester.hpp"
#include "ISysModeChangedFromHostNotifier.hpp"

namespace stm
{

class IEcuModeEventNotifier;

namespace ecu
{
class ErrorReporter;

class EcuModeMgrInternal : public mcu::ISysModeChangedFromHostNotifier
{
public:
    EcuModeMgrInternal(
        IEcuModeCustomer &customer,
        uint8_t index,
        msg_loop::EventHelper &event_helper,
        ErrorReporter &error_reporter,
        uint32_t get_mcu_mode_interval_ms,
        uint32_t max_times,
        int32_t heartbeat_interval_ms);
    ~EcuModeMgrInternal() noexcept override;

    EcuModeMgrInternal(const EcuModeMgrInternal&) = delete;
    EcuModeMgrInternal(EcuModeMgrInternal&& that) = delete;
    EcuModeMgrInternal& operator=(const EcuModeMgrInternal& that) = delete;
    EcuModeMgrInternal& operator=(EcuModeMgrInternal&&) = delete;

    void Init();
    void Run() const;
    void Stop() const;

    void RegisterEventNotifier(IEcuModeEventNotifier *event_notifier)
    {
        _observers.push_back(event_notifier);
    }

    uint8_t GetIndex() const
    {
        return _index;
    }
#ifdef ECU_MODE_HAS_SLAVE
    void IPC_receivePeerEcuMode(uint8_t index, ecu::SysModeType sys_mode);
    void IPC_handleRequestEcuMode() const;
#endif

    void IPC_handleMcuHeartBeat() {}
    void ReceiveSysModeFromHost(ecu::SysModeType sys_mode) override;

private:

    void handlePrepareShutdown(Message &msg) const;

#ifdef ECU_MODE_HAS_SLAVE
    void receivePeerEcuMode(uint8_t index, ecu::SysModeType sys_mode);

    void handleRequestEcuMode() const;

    /// @brief used to detect the alive of peer ecu
    ///        if online, then get its ecu mode
    void request_peerEcuAliveDetection();
#endif

    /// @brief called in timer to tell mcu that soc is alive periodically
    void triggerHeartbeat();

    void handleReceiveSysMode(ecu::SysModeType sys_mode);

private:
    IEcuModeCustomer &_customer;
    const uint8_t _index;

    msg_loop::EventHelper &_event_helper;

    ErrorReporter &_error_reporter;

    ecu::SysModeType _sys_mode;

    int32_t _heartbeat_interval_ms;

    std::vector<IEcuModeEventNotifier*> _observers{};

    using RepeatedTimer = msg_loop::RepeatedTimer<EcuModeMgrInternal>;
    RepeatedTimer::Ptr _heartbeat_timer{nullptr};

#ifdef ECU_MODE_HAS_SLAVE
    RetriedRequester _peer_ecu_alive_check_requester;
#endif


};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_ECU_MODE_MGR_HPP
