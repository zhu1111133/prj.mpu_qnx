#include "message_sd_impl.h"

#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
message_sd_impl::message_sd_impl()
    : m_reboot_enabled(true),
      m_unicast_enabled(true),
      m_length_of_entries(0),
      m_length_of_options(0)
{
}

message_sd_impl::~message_sd_impl()
{
}

void message_sd_impl::insert(const ara::core::Vector<option_ptr_t>& rx_options)
{
}

void message_sd_impl::insert(const option_ptr_t& option)
{
    options.emplace_back(option);
}

void message_sd_impl::insert(const entry_ptr_t& entry)
{
}

void message_sd_impl::insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options)
{
}

ara::core::Vector<entry_ptr_t> message_sd_impl::get_entries()
{
    return shared_from_this()->entries;
}

ara::core::Vector<option_ptr_t> message_sd_impl::get_options()
{
    return shared_from_this()->options;
}

bool message_sd_impl::get_option_index(const option_ptr_t& option, uint16_t& option_index)
{
    if(option->get_type() == option_type::UNKNOWN)
    {
        return false;
    }
    else
    {
        option_index = 1;

        return true;
    }
}

} // namespace someip
} // namespace com
} // namespace ara
