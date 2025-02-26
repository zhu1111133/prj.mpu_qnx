#ifndef SOMEIP_LIB_SD_TX_FIND_H
#define SOMEIP_LIB_SD_TX_FIND_H

#include "log_manager.h"
#include "primitive_types.h"
#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
class tx_find_service : public std::enable_shared_from_this<tx_find_service>
{
public:
    tx_find_service(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_major_version(major_ver),
          m_minor_version(minor_ver)
    {
        m_stop_state_machine_flag = false;
    }
    ~tx_find_service()
    {
    }
    ara::core::Vector<service_discovery_config_s> get_sd_endpoint_list()
    {
        return m_src_dst_endpoint_list;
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
        return m_major_version;
    }
    minor_version_t get_minor_ver()
    {
        return m_minor_version;
    }
    ara::core::Vector<service_discovery_config_s> m_src_dst_endpoint_list;
    bool m_stop_state_machine_flag;
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    minor_version_t m_minor_version;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_TX_FIND_H
