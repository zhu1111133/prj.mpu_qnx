//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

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
    vector_converter_impl bytes;
    static_cast<void>(bytes.base_vector_.insert(bytes.base_vector_.cend(), stream, stream + size));

    vector_get_ip_option(bytes);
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
    vector_converter_impl bytes;

    if (vector_set_ip_option(bytes))
    {
        bytes.get_converted(p_vector);
    }
    else
    {
        p_vector.clear();
        p_vector.shrink_to_fit();
    }
}

/**
 * \brief Converts IP Option object to bytes
 * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
 * \return
 */
bool ip_option_impl::vector_set_ip_option(vector_converter_impl& option_byte_vector) const
{
    uint8_t reserve_second  = 0U;
    option_type type        = get_type();
    IP_address_t ip_address = get_IP_address();

    // set data to byte vector

    static_cast<void>(vector_set_option_common_fields(option_byte_vector));
    if ((type == option_type::IPv4_ENDPOINT) || (type == option_type::IPv4_MULTICAST))
    {
        if ((m_length != 0x0009U) || (m_ip_address.size() != 4U))
        {
            return false;
        }
        else
        {
            for (size_t i = 0U; i < 4U; i++)
            {
                option_byte_vector.convert_to_bytes(ip_address[i]);
            }
        }
    }
    option_byte_vector.convert_to_bytes(reserve_second);
    option_byte_vector.convert_to_bytes(static_cast<uint8_t>(get_protocol()));
    option_byte_vector.convert_to_bytes(static_cast<uint16_t>(get_port()));

    return true;
}

/**
 * \brief Converts IP Option from bytes to object
 * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
 */
void ip_option_impl::vector_get_ip_option(vector_converter_impl& option_byte_vector)
{
    option_type type;
    IP_address_t ip_address;
    uint8_t reserve_second = 0U;
    uint8_t protocol;
    uint16_t port;

    // get data from byte vector

    vector_get_option_common_fields(option_byte_vector);

    type = get_type();
    if ((type == option_type::IPv4_ENDPOINT) || (type == option_type::IPv4_MULTICAST))
    {
        uint8_t octet;

        for (int i = 0; i < 4; i++)
        {
            option_byte_vector.convert_to_object(octet);
            ip_address.emplace_back(octet);
        }
    }

    option_byte_vector.convert_to_object(reserve_second);
    option_byte_vector.convert_to_object(protocol);
    option_byte_vector.convert_to_object(port);

    m_ip_address = ip_address;
    set_reserved(reserve_second);
    set_protocol(static_cast<protocol_type>(protocol));
    set_port(port);
}

} // namespace someip
} // namespace com
} // namespace ara
