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
class ip_option_impl : public option_impl
{
public:
    ip_option_impl()
    {
    }
    ip_option_impl(uint16_t port, protocol_type protocol, const IP_address_t& address)
    {
        m_port       = port;
        m_protocol   = protocol;
        m_ip_address = address;
    }
    ip_option_impl(uint8_t stream[], int size)
    {
    }
    ~ip_option_impl() override
    {
    }

    uint32_t get_IP_address_integer()
    {
        uint32_t ipv4_address = 0;
        if (m_ip_address.size() == 4)
        {
            ipv4_address |= m_ip_address[0] << 24;
            ipv4_address |= m_ip_address[1] << 16;
            ipv4_address |= m_ip_address[2] << 8;
            ipv4_address |= m_ip_address[3];
        }

        return ipv4_address;
    }
    protocol_type get_protocol()
    {
        return m_protocol;
    }
    port_t get_port()
    {
        return m_port;
    }

    port_t m_port;
    protocol_type m_protocol;
    IP_address_t m_ip_address;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
