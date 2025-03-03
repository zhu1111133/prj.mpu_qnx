#ifndef SOMEIPSD_MESSAGE_SD_IMPL_H
#define SOMEIPSD_MESSAGE_SD_IMPL_H

#include "ara/core/vector.h"
#include "defines.h"
#include "entry_impl.h"
#include "ip_option_impl.h"
#include "message_impl.h"
#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using entry_ptr_t  = std::shared_ptr<entry_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

class message_sd_impl : public message_impl, public std::enable_shared_from_this<message_sd_impl>
{
public:
    message_sd_impl();
    ~message_sd_impl() override;

    void insert(const option_ptr_t& option);
    void insert(const entry_ptr_t& entry);
    void insert(const ara::core::Vector<option_ptr_t>& rx_options);
    void insert(const entry_ptr_t& entry, const ara::core::Vector<option_ptr_t>& rx_options);
    bool get_option_index(const option_ptr_t& option, uint16_t& option_index);

    ara::core::Vector<entry_ptr_t> get_entries();
    ara::core::Vector<option_ptr_t> get_options();

private:
    bool m_reboot_enabled;
    bool m_unicast_enabled;
    uint32_t m_length_of_entries;
    uint32_t m_length_of_options;

    ara::core::Vector<option_ptr_t> options;
    ara::core::Vector<entry_ptr_t> entries;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
