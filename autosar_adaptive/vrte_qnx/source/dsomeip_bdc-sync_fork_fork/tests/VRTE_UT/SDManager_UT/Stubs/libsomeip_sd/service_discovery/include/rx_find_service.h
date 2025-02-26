#ifndef SOMEIP_LIB_SD_RX_FIND_H
#define SOMEIP_LIB_SD_RX_FIND_H

#include "sd_defines.h"
#include "tx_offer_service.h"

namespace ara
{
namespace com
{
namespace someip
{
using tx_offer_list_t           = ara::core::Vector<std::shared_ptr<tx_offer_service>>;
using rx_find_cbk_t             = std::function<void(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major_ver,
                                         minor_version_t minor_ver,
                                         const ip_endpoint_t& src_endpoint)>;
using rx_response_time_stub_cbk = std::function<void(delay_t response_delay, ip_endpoint_t src_endpoint)>;

class rx_find_service : public std::enable_shared_from_this<rx_find_service>
{
public:
    rx_find_service()
    {
    }
    rx_find_service(service_id_t service_id,
                    instance_id_t instance_id,
                    major_version_t major_ver,
                    minor_version_t minor_ver)
        : m_service_id(service_id), m_instance_id(instance_id), m_major_version(major_ver), m_minor_version(minor_ver)
    {
    }
    ~rx_find_service()
    {
    }

    void set_offer_service_list(const tx_offer_list_t& tx_offer_list)
    {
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
    tx_offer_list_t get_offer_service_list()
    {
        return m_offer_service_list;
    }
    int get_running_timers_count()
    {
        return m_running_timers_count;
    }

    void start_response_timer(delay_t response_delay, const ip_endpoint_t& src_endpoint)
    {
        if (m_response_cbk && (response_delay != 0))
        {
            m_response_cbk(response_delay, src_endpoint);
        }
    }
    void set_send_offer_service_cbk(const rx_find_cbk_t& callback)
    {
    }

    void set_response_timer_stub_cbk(rx_response_time_stub_cbk callback)
    {
        m_response_cbk = callback;
    }

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    minor_version_t m_minor_version;
    rx_response_time_stub_cbk m_response_cbk;

    tx_offer_list_t m_offer_service_list;
    int m_running_timers_count{0};
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_FIND_H
