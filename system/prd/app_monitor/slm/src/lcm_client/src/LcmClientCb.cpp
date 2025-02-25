#include "lcm_client/LcmClientCb.hpp"

#include "ILcmStateReceiver.hpp"

#include "log/Log.hpp"

namespace prd
{
namespace lcm
{

LcmClientCb::LcmClientCb(ILcmStateReceiver &lcm_state_receiver)
    : lcm_state_receiver_(lcm_state_receiver)
{

}

void LcmClientCb::onshutdown_prepare()
{
    PRD_Log(Severity::INFO, "Enter into SHUTDOWN_PREPARE state");

    lcm_state_receiver_.shutdown_prepare();
}

void LcmClientCb::onshutdown()
{
    PRD_Log(Severity::INFO, "Enter into SHUTDOWN state");

    lcm_state_receiver_.shutdown();
}

void LcmClientCb::onsuspending()
{
    PRD_Log(Severity::INFO, "Enter into SUSPEND state");
    lcm_state_receiver_.suspending();
}

void LcmClientCb::onresuming()
{
    PRD_Log(Severity::INFO, "Enter into RESUME state");
    lcm_state_receiver_.resuming();
}

}  // namespace lcm
}  // namespace prd

