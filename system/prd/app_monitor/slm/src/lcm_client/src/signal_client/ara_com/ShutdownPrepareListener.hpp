#ifndef LCM_CLIENT_SRC_SIGNAL_CLIENT_ARA_COM_SHUTDOWN_PREPARE_LISTENER_HPP_
#define LCM_CLIENT_SRC_SIGNAL_CLIENT_ARA_COM_SHUTDOWN_PREPARE_LISTENER_HPP_
#include <memory>
#include "signal_client/IShutdownPrepareListener.hpp"
#include "ara/sm/triggerout_osmstate_proxy.h"

namespace prd
{
namespace lcm
{

class ShutdownPrepareListener : public IShutdownPrepareListener
{
public:
    ShutdownPrepareListener() = default;
    ~ShutdownPrepareListener() override; /*PRQA S 0204 ++ #RB_DEVIATION_PJ-W3_qacpp_0204*/
    ShutdownPrepareListener(const ShutdownPrepareListener&) = delete;
    ShutdownPrepareListener& operator=(const ShutdownPrepareListener&) = delete;

    void Register(IShutdownPrepareNotifier &notifier) override;
    void UnRegister() override;
private:
    bool subscribe(ara::com::ServiceHandleContainer<ara::sm::proxy::TriggerOut_OsmStateProxy::HandleType> container, IShutdownPrepareNotifier &notifier);
    void receiveNotifyOsmState(IShutdownPrepareNotifier &notifier) const;

    std::unique_ptr<ara::sm::proxy::TriggerOut_OsmStateProxy> osm_state_proxy_;
    ara::com::FindServiceHandle _handle{};
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_SRC_SIGNAL_CLIENT_ARA_COM_SHUTDOWN_PREPARE_LISTENER_HPP_ */
