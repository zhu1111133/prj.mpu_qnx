#include "factory/PowerModeReceiver.hpp"
#include "lcm_client/LcmClient.hpp"
#include "lcm_client/LcmClientCb.hpp"

#include "log/Log.hpp"

namespace prd
{
namespace lcm
{

LcmClient::LcmClient(PowerModeReceiver &pm_client, LcmClientCb *cb)
    : ILcmSocReset()
    , worker_("lcm_client")
    , pm_client_{pm_client}
    , cb_{cb}
{

}

void LcmClient::start()
{
    const auto ignored = worker_.start();
    static_cast<void>(ignored);

    pm_client_.init(worker_);

    pm_client_.SetCb(cb_);

    pm_client_.start();

}

void LcmClient::cancel()
{   
    pm_client_.stop();

    worker_.exit(1);
}

void LcmClient::join()
{
    const auto ignored = worker_.join();
    static_cast<void>(ignored);
}

void LcmClient::do_socreset(const std::string &name)
{
    pm_client_.ResetSoc(name);
}

bool LcmClient::connected() const
{ 
    return pm_client_.Connected();
}

}  // namespace lcm
}  // namespace prd

