#ifndef LCM_CLIENT_INC_SIGNAL_CLIENT_RAW_CLIENT_H_
#define LCM_CLIENT_INC_SIGNAL_CLIENT_RAW_CLIENT_H_
#include <memory>

#include "utils/PrdFdbus.h"

#include "factory/PowerModeReceiver.hpp"
#include "signal_client/IShutdownPrepareListener.hpp"

namespace prd
{
namespace lcm
{

class LcmClientCb;

class SignalClient : public PowerModeReceiver, public IShutdownPrepareNotifier
{
public:
    explicit SignalClient(IShutdownPrepareListener *listener);
    ~SignalClient() noexcept override = default;
    SignalClient(const SignalClient&) = delete;
    SignalClient& operator=(const SignalClient&) = delete;

    void SetCb(std::shared_ptr<LcmClientCb> &cb) override;
    void init(CBaseWorker &worker) override;
    void start() override;
    void stop() override;
    void ResetSoc(const std::string &name) override;
    bool Connected() const override;
    void shutdownPrepare() override;

private:
    std::shared_ptr<LcmClientCb> cb_{};
    std::unique_ptr<IShutdownPrepareListener> listener_;
    static const int32_t PERIOD = 500; // 500ms  
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_INC_SIGNAL_CLIENT_RAW_CLIENT_H_ */
