#ifndef SOMEIP_LIB_SD_TX_SUBSCRIBE_H
#define SOMEIP_LIB_SD_TX_SUBSCRIBE_H

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/core/map.h"
#include "primitive_types.h"
#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
struct local_subscriber_s
{
    ara::core::Vector<ara::core::String> client_name_list;
};

using endpoint_client_map_t = ara::core::Map<source_endpoint_s, std::shared_ptr<local_subscriber_s>>;

class tx_subscribe : public std::enable_shared_from_this<tx_subscribe>
{
public:
    tx_subscribe(service_id_t service_id,
                instance_id_t instance_id,
                major_version_t major_ver,
                eventgroup_id_t eventgroup_id)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_major_ver(major_ver),
          m_eventgroup_id(eventgroup_id)
    {
    }
    ~tx_subscribe()
    {
    }
    
    void add_client_endpoint(const source_endpoint_s& src_endpoint,
                                       std::shared_ptr<local_subscriber_s> local_subscriber)
    {
        m_endpoint_client_map.emplace(src_endpoint, local_subscriber);
    }
    ara::core::Vector<std::shared_ptr<local_subscriber_s>> get_client_endpoint_list()
    {
        ara::core::Vector<std::shared_ptr<local_subscriber_s>> endpoint_list;
        for (auto& get_client_endpoint : m_endpoint_client_map)
        {
            endpoint_list.emplace(endpoint_list.end(), get_client_endpoint.second);
        }
        return endpoint_list;
    }
    service_id_t get_service_id()
    {
        return m_service_id;
    }
    instance_id_t get_instance_id()
    {
        return m_instance_id;
    }
    major_version_t get_major_ver()
    {
        return m_major_ver;
    }
    eventgroup_id_t get_eventgroup_id()
    {
        return m_eventgroup_id;
    }
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;
    eventgroup_id_t m_eventgroup_id;
    endpoint_client_map_t m_endpoint_client_map;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_SUBSCRIBE_H
