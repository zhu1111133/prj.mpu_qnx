#include "ip_option_impl.h"

#include "enumeration_types.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
ip_option_impl::ip_option_impl() : m_port(0), m_protocol(protocol_type::INIT), m_reserved(0)
{
    set_type(option_type::IPv4_ENDPOINT);
}

ip_option_impl::ip_option_impl(uint16_t port, protocol_type protocol, const IP_address_t& address)
    : m_port(port), m_protocol(protocol), m_ip_address(address), m_reserved(0)
{
}

ip_option_impl::ip_option_impl(uint8_t stream[], int size)
{
    if (stream[2] == 4)
    {
        set_type(option_type::IPv4_ENDPOINT);
        set_length(static_cast<uint16_t>(size));
    }
    else if (stream[2] == 20)
    {
        set_type(option_type::IPv4_MULTICAST);
    }
}

ip_option_impl::~ip_option_impl()
{
}

void ip_option_impl::set_reserved(uint8_t reserved)
{
    m_reserved = reserved;
}

IP_address_t ip_option_impl::get_IP_address() const
{
    return m_ip_address;
}

protocol_type ip_option_impl::get_protocol() const
{
    return m_protocol;
}

void ip_option_impl::set_protocol(protocol_type protocol)
{
    m_protocol = protocol;
}

port_t ip_option_impl::get_port() const
{
    return m_port;
}

uint8_t ip_option_impl::get_reserved_() const
{
    return m_reserved;
}

void ip_option_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
}

} // namespace someip
} // namespace com
} // namespace ara
