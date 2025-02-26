#ifndef SOMEIP_IP_OPTION_IMPL_H
#define SOMEIP_IP_OPTION_IMPL_H

#include "enumeration_types.h"
#include "option_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
extern bool m_get_protocol_invoked;

class ip_option_impl : public option_impl
{
public:
    ip_option_impl()
    {
    }
    ip_option_impl(option_type type)
    {
        set_type(type);
    }
    ~ip_option_impl() override
    {
    }
    void set_protocol(protocol_type protocol)
    {
        m_protocol = protocol;
    }
    void set_port(port_t port)
    {
        m_port = port;
    }

    uint32_t get_IP_address_integer()
    {
        uint32_t ipv4_address = 0U;
        if (m_ip_address.size() == 4U)
        {
            ipv4_address |= static_cast<uint32_t>(m_ip_address[0U]) << 24U;
            ipv4_address |= static_cast<uint32_t>(m_ip_address[1U]) << 16U;
            ipv4_address |= static_cast<uint32_t>(m_ip_address[2U]) << 8U;
            ipv4_address |= m_ip_address[3U];
        }

        return ipv4_address;
    }
    protocol_type get_protocol()
    {
        m_get_protocol_invoked = true;
        return m_protocol;
    }
    port_t get_port()
    {
        return m_port;
    }

    protocol_type m_protocol;
    port_t m_port;
    IP_address_t m_ip_address{};
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
