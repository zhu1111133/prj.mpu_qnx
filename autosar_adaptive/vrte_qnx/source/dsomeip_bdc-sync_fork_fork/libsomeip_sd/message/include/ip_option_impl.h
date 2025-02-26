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
/**
 * \brief Message class used for methods used for IP Options
 */
class ip_option_impl : public option_impl
{
public:
    /**
     * \brief Constructor
     */
    ip_option_impl();
    /**
     * \brief Constructor
     * \param[in] port Port of Endpoint Option
     * \param[in] protocol Protocol of Endpoint Option
     * \param[in] address IP Address of Endpoint Option
     */
    ip_option_impl(uint16_t port, protocol_type protocol, const IP_address_t& address);
    /**
     * \brief Constructor
     * \param[in] stream[]
     * \param[in] size
     */
    ip_option_impl(uint8_t stream[], int size);
    /**
     * \brief Destructor
     * \brief This function is deleted
     */
    ~ip_option_impl() override;
    // rule of five
    ip_option_impl(const ip_option_impl&) = delete;
    ip_option_impl(ip_option_impl&&)      = delete;
    ip_option_impl& operator=(const ip_option_impl&) = delete;
    ip_option_impl& operator=(ip_option_impl&&) = delete;

    /**
     * \brief Sets the protocol
     * \param[in] protocol Value of protocol type
     */
    void set_protocol(protocol_type protocol);
    /**
     * \brief Sets the port
     * \param[in] port Value of port in uint16_t format
     */
    void set_port(uint16_t port);
    /**
     * \brief Sets the reserved
     * \param[in] reserved Value of reserved in uint8_t format
     */
    void set_reserved(uint8_t reserved);
    /**
     * \brief Retrieves the IP address
     * \return IP address value in uint8_t format
     */
    IP_address_t get_IP_address() const;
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
    /**
     * \brief Retrieves the protocol
     * \return Protocol value
     */
    protocol_type get_protocol() const;
    /**
     * \brief Retrieves the port
     * \return Port value
     */
    port_t get_port() const;
    /**
     * \brief Retrieves the reserved
     * \return Reserved value
     */
    uint8_t get_reserved_() const;
    /**
     * \brief Converts IP Option to bytes
     * \param[in] p_vecotr Vector that will be converted to bytes
     * \return IP Option bytes as vector of uint8_t
     */
    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;

    /**
     * \brief Converts IP Option object to bytes
     * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
     * \return True if success, otherwise False
     */
    bool vector_set_ip_option(vector_converter_impl& option_byte_vector) const;
    /**
     * \brief Converts IP Option from bytes to object
     * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
     */
    void vector_get_ip_option(vector_converter_impl& option_byte_vector);

private:
    port_t m_port            = 0U;
    protocol_type m_protocol = protocol_type::INIT;
    IP_address_t m_ip_address{};
    uint8_t m_reserved = 0U;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
