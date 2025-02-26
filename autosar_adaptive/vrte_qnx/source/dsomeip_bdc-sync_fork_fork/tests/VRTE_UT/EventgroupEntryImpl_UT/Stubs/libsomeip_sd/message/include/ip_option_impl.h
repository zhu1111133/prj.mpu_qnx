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
    ip_option_impl();
    ip_option_impl(uint16_t, protocol_type, const IP_address_t&);
    ip_option_impl(uint8_t stream[], int size);
    ~ip_option_impl() override;

    void set_protocol(protocol_type protocol);
    void set_port(uint16_t port);
    void set_reserved(uint8_t reserved);

    IP_address_t get_IP_address() const;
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
    protocol_type get_protocol() const;
    port_t get_port() const;
    uint8_t get_reserved_() const;

    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;

    // byte vector accessors
    bool vector_set_ip_option(vector_converter_impl& option_byte_vector) const;
    void vector_get_ip_option(vector_converter_impl& option_byte_vector);

private:
    port_t m_port;
    protocol_type m_protocol;
    IP_address_t m_ip_address;
    uint8_t m_reserved;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
