#include "message_impl.h"
#include "option_impl.h"
#include "entry_impl.h"

#ifndef SOMEIPSD_MESSAGE_SD_IMPL_H
#define SOMEIPSD_MESSAGE_SD_IMPL_H

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using entry_ptr_t  = std::shared_ptr<entry_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

extern bool m_reboot_flag;

class message_sd_impl : public message_impl, public std::enable_shared_from_this<message_sd_impl>
{
public:
    void convert_message(ara::core::Vector<uint8_t>& stream)
    {
        resized_vec = stream;
    }
    void set_reboot_flag(bool enabled)
    {
        m_reboot_flag = enabled;
    }
    bool get_reboot_flag()
    {
        return m_reboot_flag;
    }
    void insert(const entry_ptr_t& entry)
    {
        m_entries.emplace_back(entry);
    }
    void insert(const ara::core::Vector<option_ptr_t>& rx_options)
    {
        m_options.insert(m_options.end(), rx_options.begin(), rx_options.end());
    }
    void insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options)
    {
        m_entries.emplace_back(entry);
        m_options.insert(m_options.end(), rx_options.begin(), rx_options.end());
    }
    ara::core::Vector<option_ptr_t> get_options()
    {
        return m_options;
    }
    ara::core::Vector<entry_ptr_t> get_entries()
    {
        return m_entries;
    }
    ara::core::Vector<uint8_t> convert_to_bytes()
    {
        ara::core::Vector<uint8_t> value;
        return value;
    }

    static ara::core::Vector<entry_ptr_t> m_entries;
    static ara::core::Vector<uint8_t> resized_vec;
    static ara::core::Vector<option_ptr_t> m_options;
    static bool m_reboot_flag;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
