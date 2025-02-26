#include "ip_option_impl.h"

#include "enumeration_types.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
ip_option_impl::ip_option_impl() : m_port(0), m_protocol(protocol_type::INIT), m_reserved(0)
{
    set_type(option_type::IPv4_ENDPOINT);
}

/**
 * \brief Constructor
 * \param[in] port Port of Endpoint Option
 * \param[in] protocol Protocol of Endpoint Option
 * \param[in] address IP Address of Endpoint Option
 */
ip_option_impl::ip_option_impl(uint16_t port, protocol_type protocol, const IP_address_t& address)
    : m_port(port), m_protocol(protocol), m_ip_address(address), m_reserved(0)
{
}

/**
 * \brief Constructor
 * \param[in] stream[]
 * \param[in] size
 */
ip_option_impl::ip_option_impl(uint8_t stream[], int size)
{
    // vector_converter_impl bytes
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

/**
 * \brief Destructor
 */
ip_option_impl::~ip_option_impl()
{
}

/**
 * \brief Sets the protocol
 * \param[in] protocol Value of protocol type
 */
void ip_option_impl::set_protocol(protocol_type protocol)
{
    m_protocol = protocol;
}

/**
 * \brief Sets the port
 * \param[in] port Value of port in uint16_t format
 */
void ip_option_impl::set_port(uint16_t port)
{
    m_port = port;
}

/**
 * \brief Sets the reserved
 * \param[in] reserved Value of reserved in uint8_t format
 */
void ip_option_impl::set_reserved(uint8_t reserved)
{
    m_reserved = reserved;
}

/**
 * \brief Retrieves the IP address
 * \return IP address value in uint8_t format
 */
IP_address_t ip_option_impl::get_IP_address() const
{
    return m_ip_address;
}

/**
 * \brief Retrieves the protocol
 * \return Protocol value
 */
protocol_type ip_option_impl::get_protocol() const
{
    return m_protocol;
}

/**
 * \brief Retrieves the port
 * \return Port value
 */
port_t ip_option_impl::get_port() const
{
    return m_port;
}

/**
 * \brief Retrieves the reserved
 * \return Reserved value
 */
uint8_t ip_option_impl::get_reserved_() const
{
    return m_reserved;
}

/**
 * \brief Converts IP Option to bytes
 * \return IP Option bytes as vector of uint8_t
 */
void ip_option_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x01);
    p_vector.emplace_back(0x02);
    p_vector.emplace_back(0x03);
    p_vector.emplace_back(0x04);
    p_vector.emplace_back(0x05);
    p_vector.emplace_back(0x06);
    p_vector.emplace_back(0x07);
    p_vector.emplace_back(0x08);
    p_vector.emplace_back(0x09);
    p_vector.emplace_back(0x0A);
    p_vector.emplace_back(0x0B);
}

/**
 * \brief Converts IP Option object to bytes
 * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
 * \return
 */
bool ip_option_impl::vector_set_ip_option(vector_converter_impl& option_byte_vector) const
{
    bool ret = true;
    return ret;
}

/**
 * \brief Converts IP Option from bytes to object
 * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
 */
void ip_option_impl::vector_get_ip_option(vector_converter_impl& option_byte_vector)
{
}

} // namespace someip
} // namespace com
} // namespace ara
