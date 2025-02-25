#include "protobuf_client/PBClient.hpp"
#include "protobuf_client/fdbus/FdbusSusdClient.hpp"

#include "log/Log.hpp"

#include "lcm_client/LcmClientCb.hpp"

using namespace com::bosch::cm::housekeeping;

namespace prd
{
namespace lcm
{

PBClient::PBClient(const char *name)
    : PowerModeReceiver()
    , name_(name)
{

}

PBClient::~PBClient()
{
}

void PBClient::SetCb(LcmClientCb *cb)
{ 
    if (psusd_client_ != nullptr) {
        psusd_client_->setCb(cb);
    }
}

void PBClient::init(CBaseWorker &worker)
{
    psusd_client_ = std::make_unique<FdbusSusdClient>(name_.c_str(), &worker);
}

void PBClient::start()
{
    if (psusd_client_ == nullptr) {
        return;
    }

    psusd_client_->enableReconnect(true);
    constexpr const char* lcm_url = LCM_URL;
    std::string url(FDB_URL_SVC);
    url.append(lcm_url);
  
    psusd_client_->connect(url.c_str());
}

void PBClient::stop()
{

}

void PBClient::ResetSoc(const std::string &name)
{
    if (psusd_client_ == nullptr) {
        return;
    }

    constexpr const char* CLIENT_NAME_PREFIX = "prd_reset";
    std::string client_name(CLIENT_NAME_PREFIX);
    client_name.append("_" + name);

    pb::susdif::SUSDSetPowerCycle request;
    request.set_requester(client_name);
    request.set_susd_power_cycle_type(pb::susdif::SUSDPowerCycleType::SUSD_RESET);          
    request.set_susd_shutdown_type(pb::susdif::SUSDShutdownType::SUSD_CONTROLLED_SHUTDOWN);  
    request.set_susd_soc_boot_target(pb::susdif::SUSDSoCBootTarget::SUSD_RTOS_NORMAL);         
    request.set_susd_vip_boot_target(pb::susdif::SUSDVipBootTarget::SUSD_VIP_NORMAL);          
    request.set_susd_power_cycle_reason(pb::susdif::SUSDPowerCycleReason::SUSD_REBOOT_REASON_ERROR_RECOVERY);
    PRD_Log(Severity::WARN, "client_name: %s, wait to reset\n", client_name.c_str());

    psusd_client_->send_shutdown_request(request);
}

bool PBClient::Connected() const
{
    if (psusd_client_ == nullptr) {
        return false;
    }    
    constexpr const char* lcm_url = LCM_URL;
    return psusd_client_->hostConnected(lcm_url);
}

}  // namespace lcm
}  // namespace prd