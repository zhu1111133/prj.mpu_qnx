#ifndef DIAG_POWER_STATE_CLIENT_H
#define DIAG_POWER_STATE_CLIENT_H

#include <string>
#include "ara/sm/triggerout_power_state_proxy.h"


namespace diag
{
namespace rbcommon
{
namespace proxy
{

using DiagPowerStateNotify = std::function<void(ara::sm::PowerStateType state)>;

class DiagPowerStateClient
{
public:
    static DiagPowerStateClient& getInstance();
    void processPowerStateData(ara::sm::PowerStateType state);
    // functions to listener
    bool subscribePowerState(DiagPowerStateNotify cbk);
    void unsubscribePowerStateService() const;

private:
    DiagPowerStateClient();
    ~DiagPowerStateClient();
    DiagPowerStateClient(const DiagPowerStateClient& copy) = delete;
    DiagPowerStateClient& operator=(const DiagPowerStateClient& assign) = delete;
    bool findAndSubscribeToPowerState();
    void receiveNotifyPowerStateData();

    static std::unique_ptr<ara::sm::proxy::TriggerOut_Power_StateProxy> m_PowerState_Proxy;
    std::vector<DiagPowerStateNotify> mVecPowerStateNotifiers;
};

} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAG_POWER_STATE_CLIENT_H
