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
        uint32_t value{0};
        return value;
    }
    protocol_type get_protocol()
    {
        return m_protocol;
    }
    port_t get_port()
    {
        return m_port;
    }

    protocol_type m_protocol;
    port_t m_port;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
