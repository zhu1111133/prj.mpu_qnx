#ifndef SOMEIP_LOCAL_GATEWAY_H
#define SOMEIP_LOCAL_GATEWAY_H

#include "sd_handler_types.h"
#include "service_discovery_manager.h"

#include <ara/core/string.h>

namespace ara
{
namespace com
{
namespace someip
{
class local_gateway : public std::enable_shared_from_this<local_gateway>
{
public:
    local_gateway(const ara::core::String& apl_name);
    virtual ~local_gateway();

    bool init();
    void start();
    void stop();

    void register_availability_handler(const sd_availability_handler_t& handler);
    void register_subscription_handler(const sd_subscription_handler_t& handler);
    void register_subscriber_handler(const sd_subscriber_handler_t& handler);
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler);
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version);
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version);
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version);
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version);
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major_version,
                   eventgroup_id_t eventgroup_id,
                   const ara::core::Map<protocol_type, endpoint_t>& endpoints);
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_version,
                     eventgroup_id_t eventgroup_id,
                     const ara::core::Map<protocol_type, endpoint_t>& endpoints);

private:
    ara::core::String m_apl_name;
    service_discovery_manager& m_sd_mgr;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LOCAL_GATEWAY_H
