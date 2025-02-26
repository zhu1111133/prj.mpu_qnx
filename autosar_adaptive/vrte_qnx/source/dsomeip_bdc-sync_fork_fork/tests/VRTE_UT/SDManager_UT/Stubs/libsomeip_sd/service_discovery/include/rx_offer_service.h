#ifndef SOMEIP_LIB_SD_RX_OFFER_H
#define SOMEIP_LIB_SD_RX_OFFER_H

#include "option_impl.h"
#include "sd_defines.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
using offer_ttl_expire_cbk_t = std::function<
    void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver)>;
using offer_response_cbk_t
    = std::function<void(service_id_t service_id, instance_id_t instance_id, major_version_t major_ver)>;
using option_ptr_t = std::shared_ptr<option_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

extern bool m_stop_offer_ttl_timer_invoked;
extern bool m_response_timer_invoked;
extern offer_service_state m_offer_state;

class rx_offer_service : public std::enable_shared_from_this<rx_offer_service>
{
public:
    rx_offer_service()
    {
    }
    rx_offer_service(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_ver,
                     minor_version_t minor_ver)
        : m_service_id(service_id),
          m_instance_id(instance_id),
          m_major_version(major_ver),
          m_minor_version(minor_ver)
    {
    }
    ~rx_offer_service()
    {
    }

    void set_service_id(service_id_t service_id)
    {
        m_service_id = service_id;
    }

    void set_instance_id(instance_id_t instance_id)
    {
        m_instance_id = instance_id;
    }

    void set_major_ver(major_version_t major_ver)
    {
        m_major_version = major_ver;
    }

    void set_offer_ttl(uint32_t offer_ttl)
    {
    }
    void set_offer_state(offer_service_state state)
    {
        m_offer_state = state;
    }
    void set_eventgroup_list(const ara::core::Vector<eventgroup_id_t>& eventgroup_list)
    {
    }
    void set_server_endpoint(const ip_endpoint_t& server_endpoint)
    {
        m_server_endpoint = server_endpoint;
    }
    void set_ipv4_options(const option_arr_t& options)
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
    ip_endpoint_t get_server_endpoint()
    {
        return m_server_endpoint;
    }
    option_arr_t get_ipv4_options()
    {
        option_arr_t value;
        return value;
    }

    // Offer TTL Timer
    void set_offer_ttl_expire_callback(const offer_ttl_expire_cbk_t& callback)
    {
        m_offer_ttl_expire_cbk = callback;
    }
    void start_offer_ttl_timer()
    {
        if (m_offer_ttl_expire_cbk)
        {
            m_offer_ttl_expire_cbk(m_service_id, m_instance_id, m_major_version, m_minor_version);
        }
    }
    void stop_offer_ttl_timer()
    {
        m_stop_offer_ttl_timer_invoked = true;
    }

    // Request-Response Timer
    void set_response_callback(const offer_response_cbk_t& callback)
    {
        m_response_cbk = callback;
    }
    void start_response_timer(delay_t delay)
    {
        m_response_timer_invoked = true;
        if (m_response_cbk)
        {
            m_response_cbk(m_service_id, m_instance_id, m_major_version);
        }
    }

    offer_ttl_expire_cbk_t m_offer_ttl_expire_cbk;
    offer_response_cbk_t m_response_cbk;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_version;
    minor_version_t m_minor_version;
    ip_endpoint_t m_server_endpoint;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_SD_RX_OFFER_H
