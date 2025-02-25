#include <atomic>
#include <csignal> /*PRQA S 5187 ++ #RB_DEVIATION_PJ-W3_ascm_5187*/

#include <memory>

#include "signal_client/SignalClient.hpp"

#include "log/Log.hpp"

#include "lcm_client/LcmClientCb.hpp"

namespace prd
{
namespace lcm
{

static std::atomic<bool> s_shutdown_signal{false};
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    s_shutdown_signal = true;
}



SignalClient::SignalClient(IShutdownPrepareListener *listener)
    : PowerModeReceiver()
    , IShutdownPrepareNotifier()
    , listener_(listener)
{
    static_cast<void>(std::signal(SIGTERM, &signalHandler)); /*PRQA S 5022 ++ #RB_DEVIATION_PJ-W3_certcppcm_5022*/ /*PRQA S 0228 ++ #RB_DEVIATION_PJ-W3_qacpp_0228*/
}

void SignalClient::SetCb(std::shared_ptr<LcmClientCb> &cb)
{
    cb_ = cb;
}

void SignalClient::init(CBaseWorker &worker)
{
    static_cast<void>(worker);
    if (listener_ != nullptr) {
        listener_->Register(*this);
    }
}

void SignalClient::start()
{
    if (cb_ == nullptr) {
        return;
    }

    while (s_shutdown_signal == false) {
        const auto ignored = usleep(PERIOD * 1000);
        static_cast<void>(ignored);
    }

    cb_->onshutdown_prepare();
    cb_->onshutdown();
}

void SignalClient::stop()
{
    if (listener_ != nullptr) {
        listener_->UnRegister();
    }
}

void SignalClient::ResetSoc(const std::string &name)
{
    static_cast<void>(name);
}

bool SignalClient::Connected() const
{
    return false;
}

void SignalClient::shutdownPrepare()
{
    if (cb_) {
        cb_->onshutdown_prepare();
    }
}

}  // namespace lcm
}  // namespace prd
