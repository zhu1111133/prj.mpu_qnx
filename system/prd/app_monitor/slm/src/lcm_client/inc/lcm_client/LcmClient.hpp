#ifndef SRC_LCM_CLIENT_INC_LCM_CLIENT_LCM_CLIENT_HPP_
#define SRC_LCM_CLIENT_INC_LCM_CLIENT_LCM_CLIENT_HPP_
#include <memory>

#include <string>
#include "utils/PrdFdbus.h"

#include "ILcmSocReset.hpp"

namespace prd
{
namespace lcm
{
class PowerModeReceiver;
class LcmClientCb;

class LcmClient : public ILcmSocReset
{
public:
    LcmClient(PowerModeReceiver &pm_client, LcmClientCb *cb);
    ~LcmClient() noexcept override = default;
    LcmClient(LcmClient&) = delete;
    LcmClient(const LcmClient&) = delete;
    LcmClient& operator=(const LcmClient&) = delete;

    void do_socreset(const std::string &name) override;
    void start();
    void cancel();
    void join();

    /// @brief used to sync between start() && do_socreset()
    /// @return 
    bool connected() const;
private:
    CBaseWorker worker_;
    PowerModeReceiver &pm_client_;
    std::shared_ptr<LcmClientCb> cb_;
};

}  // namespace lcm
}  // namespace prd

#endif /* SRC_LCM_CLIENT_INC_LCM_CLIENT_LCM_CLIENT_HPP_ */
