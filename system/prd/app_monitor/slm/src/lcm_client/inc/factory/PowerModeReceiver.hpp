#ifndef LCM_CLIENT_INC_POWER_MODE_RECEIVER_H_
#define LCM_CLIENT_INC_POWER_MODE_RECEIVER_H_
#include <memory>
#include <string>

#include "utils/PrdFdbus.h"

namespace prd
{
namespace lcm
{

class LcmClientCb;

class PowerModeReceiver
{
public:
    PowerModeReceiver() = default;
    virtual ~PowerModeReceiver() noexcept = default;

    virtual void SetCb(std::shared_ptr<LcmClientCb> &cb) = 0;
    virtual void init(CBaseWorker &worker) = 0;
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void ResetSoc(const std::string &name) = 0;

    virtual bool Connected() const = 0;

    static PowerModeReceiver* Create();
};

}  // namespace lcm
}  // namespace prd

#endif /* LCM_CLIENT_INC_POWER_MODE_RECEIVER_H_ */
