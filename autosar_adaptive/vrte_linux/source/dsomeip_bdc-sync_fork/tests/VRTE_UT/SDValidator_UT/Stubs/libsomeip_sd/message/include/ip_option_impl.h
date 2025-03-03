#ifndef SOMEIP_IP_OPTION_IMPL_H
#define SOMEIP_IP_OPTION_IMPL_H

#include "option_impl.h"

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
    ~ip_option_impl() override
    {
    }

    IP_address_t get_IP_address() const
    {
        return m_ip_address;
    }
    protocol_type get_protocol() const
    {
        return m_protocol;
    }
    port_t get_port() const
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
