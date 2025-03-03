#include "message_sd_impl.h"

#ifndef SOMEIP_SD_VALIDATOR_H
#define SOMEIP_SD_VALIDATOR_H

namespace ara
{
namespace com
{
namespace someip
{

extern bool m_was_valid_sd_someip_header_invoked;
extern bool m_was_valid_length_invoked;
extern bool m_is_msg_valid;
extern bool m_is_multicast;

class sd_validator
{
public:
    static bool is_valid_offer_service(entry_ptr_t offer_entry_opt, ara::core::Vector<option_ptr_t>& options)
    {
        return m_valid_offer_service;
    }
    static bool is_valid_find_service(entry_ptr_t find_entry_opt, ara::core::Vector<option_ptr_t>& options)
    {
        return m_valid_find_service;
    }
    static bool is_valid_subscribe(entry_ptr_t subscribe_opt, ara::core::Vector<option_ptr_t>& options)
    {
        return m_valid_subscribe;
    }
    static bool is_valid_subscribe_ack_nack(entry_ptr_t subscribe_opt, ara::core::Vector<option_ptr_t>& options)
    {
        return m_valid_sub_ack_nack;
    }

    static bool is_valid_sd_someip_header(ara::core::Vector<uint8_t>& rcv_sd_msg_vec)
    {
    	m_was_valid_sd_someip_header_invoked = true;
        return m_is_msg_valid;
    }
    static bool has_valid_length(ara::core::Vector<uint8_t>& buffer)
    {
        m_was_valid_length_invoked = true;
        return m_is_msg_valid;
    }
    static bool is_within_ipv4_address_range(uint32_t addr, bool multicast)
    {
        return m_is_multicast;
    }

    static bool m_valid_find_service;
    static bool m_valid_offer_service;
    static bool m_valid_subscribe;
    static bool m_valid_sub_ack_nack;
};
} // namespace someip
} // namespace com
} // namespace ara

#endif
